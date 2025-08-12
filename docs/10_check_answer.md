# بخش 10: تابع بررسی پاسخ

## هدف
مقایسه پاسخ کاربر با جواب صحیح برای انواع مختلف سوالات ریاضی در بازی، با دقت و مدیریت خطا.

## انواع مقایسه
- **OP**: مقایسه عددی (تبدیل string به double)
- **EQ**: مقایسه عددی (مقدار x)
- **Q2**: مقایسه آرایه‌ای (ریشه‌های معادله درجه دوم)
- **FUNC**: مقایسه عددی (مقدار تابع)

## توابع اصلی

### 1. checkAnswer
تابع اصلی برای مقایسه پاسخ کاربر با جواب صحیح بر اساس نوع سوال.

```cpp
bool checkAnswer(const string& user, const string& correct, QuestionType type);
```

### 2. stringToDouble
تبدیل رشته به عدد اعشاری با مدیریت خطا.

```cpp
double stringToDouble(const string& s, bool& ok);
```

### 3. compareDoubles
مقایسه دو عدد اعشاری با تحمل خطای محاسباتی (epsilon).

```cpp
bool compareDoubles(double a, double b, double eps = 1e-6);
```

### 4. parseRoots
تجزیه رشته ریشه‌های Q2 (مثلاً "3,-2") به آرایه اعداد و مرتب‌سازی نزولی.

```cpp
int parseRoots(const string& s, double roots[2]);
```

### 5. compareRoots
مقایسه آرایه ریشه‌های کاربر و جواب صحیح با دقت اعشاری و ترتیب نزولی.

```cpp
bool compareRoots(const string& user, const string& correct);
```

## منطق مقایسه
- **OP/EQ/FUNC**: هر دو مقدار به double تبدیل و با دقت اعشاری مقایسه می‌شوند.
- **Q2**: هر دو رشته به آرایه ریشه‌ها تبدیل و به ترتیب نزولی مقایسه می‌شوند.
- خطاهای تبدیل (مثلاً ورودی غیرعددی) باعث بازگشت false می‌شود.
- تحمل خطای محاسباتی کوچک (epsilon) برای مقایسه اعداد اعشاری لحاظ می‌شود.

## مثال‌ها

### مثال 1: OP
```cpp
checkAnswer("83", "83", OP) // خروجی: true
checkAnswer("83.0", "83", OP) // خروجی: true
checkAnswer("82", "83", OP) // خروجی: false
```

### مثال 2: EQ
```cpp
checkAnswer("4", "4.0", EQ) // خروجی: true
checkAnswer("4.000001", "4.0", EQ) // خروجی: true
checkAnswer("5", "4.0", EQ) // خروجی: false
```

### مثال 3: Q2
```cpp
checkAnswer("6,-1", "6,-1", Q2) // خروجی: true
checkAnswer("-1,6", "6,-1", Q2) // خروجی: true
checkAnswer("6,0", "6,-1", Q2) // خروجی: false
checkAnswer("no_roots", "no_roots", Q2) // خروجی: true
```

### مثال 4: FUNC
```cpp
checkAnswer("15", "15.0", FUNC) // خروجی: true
checkAnswer("15.0000001", "15.0", FUNC) // خروجی: true
checkAnswer("14", "15.0", FUNC) // خروجی: false
```

## مدیریت خطاها
- اگر ورودی کاربر یا جواب صحیح قابل تبدیل به عدد نباشد، خروجی تابع false خواهد بود.
- اگر تعداد ریشه‌ها در Q2 متفاوت باشد، خروجی false است.
- اگر ترتیب ریشه‌ها متفاوت باشد اما مقادیر برابر باشند (مثلاً "-1,6" و "6,-1")، خروجی true است.
- مقادیر اعشاری با تحمل خطای کوچک (مثلاً 1e-6) مقایسه می‌شوند تا خطاهای محاسباتی نادیده گرفته شود.
- در صورت هرگونه خطای تبدیل یا ورودی نامعتبر، تابع false بازمی‌گرداند.

---