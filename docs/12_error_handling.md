# بخش 12: مدیریت خطاها و ورودی نامعتبر

## هدف
بررسی صحت ورودی و مدیریت خطاهای احتمالی در بازی ریاضی با استراتژی‌های مناسب برای حفظ پایداری برنامه.

## ساختار خطا

### ErrorType Enum
```cpp
enum ErrorType {
    INPUT_ERROR,        // خطاهای ورودی
    CALCULATION_ERROR,  // خطاهای محاسباتی
    MEMORY_ERROR,       // خطاهای حافظه
    LOGIC_ERROR,        // خطاهای منطقی
    VALIDATION_ERROR    // خطاهای اعتبارسنجی
};
```

### ErrorInfo Struct
```cpp
struct ErrorInfo {
    ErrorType type;     // نوع خطا
    string message;     // پیام خطا
    string details;     // جزئیات خطا
    bool isCritical;    // آیا خطا بحرانی است
    
    ErrorInfo(ErrorType t, const string& msg, const string& det = "", bool critical = false);
};
```

## توابع بررسی ورودی

### 1. validateDimensions
بررسی ابعاد صفحه بازی.

```cpp
bool validateDimensions(int m, int n, ErrorInfo& error);
```

**محدودیت‌ها:**
- `1 ≤ m ≤ 10` (تعداد ردیف‌ها)
- `1 ≤ n ≤ 10` (تعداد ستون‌ها)

**مثال‌ها:**
```cpp
// صحیح
validateDimensions(3, 3, error);  // true

// نادرست
validateDimensions(0, 3, error);  // false - "Invalid row dimension"
validateDimensions(11, 3, error); // false - "Invalid row dimension"
validateDimensions(3, 0, error);  // false - "Invalid column dimension"
```

### 2. validateCoordinates
بررسی مختصات خانه انتخاب شده.

```cpp
bool validateCoordinates(int row, int col, int maxRows, int maxCols, ErrorInfo& error);
```

**محدودیت‌ها:**
- `0 ≤ row < maxRows`
- `0 ≤ col < maxCols`

**مثال‌ها:**
```cpp
// صحیح
validateCoordinates(1, 2, 3, 3, error);  // true

// نادرست
validateCoordinates(-1, 2, 3, 3, error); // false - "Invalid row coordinate"
validateCoordinates(3, 2, 3, 3, error);  // false - "Invalid row coordinate"
validateCoordinates(1, -1, 3, 3, error); // false - "Invalid column coordinate"
```

### 3. validateMineCount
بررسی تعداد مین‌ها.

```cpp
bool validateMineCount(int k, int totalCells, ErrorInfo& error);
```

**محدودیت‌ها:**
- `0 ≤ k ≤ totalCells`

**مثال‌ها:**
```cpp
// صحیح
validateMineCount(2, 9, error);   // true
validateMineCount(0, 9, error);   // true

// نادرست
validateMineCount(-1, 9, error);  // false - "Invalid mine count"
validateMineCount(10, 9, error);  // false - "Too many mines"
```

### 4. validateMoveCount
بررسی تعداد حرکات.

```cpp
bool validateMoveCount(int t, ErrorInfo& error);
```

**محدودیت‌ها:**
- `1 ≤ t ≤ 100`

**مثال‌ها:**
```cpp
// صحیح
validateMoveCount(5, error);   // true
validateMoveCount(100, error); // true

// نادرست
validateMoveCount(0, error);   // false - "Invalid move count"
validateMoveCount(101, error); // false - "Too many moves"
```

### 5. validateQuestion
بررسی فرمت سوال.

```cpp
bool validateQuestion(const string& question, ErrorInfo& error);
```

**فرمت‌های مجاز:**
- `OP:expression` - عبارات ساده
- `EQ:equation` - معادلات درجه اول
- `Q2:equation` - معادلات درجه دوم
- `f(x):polynomial` - توابع چندجمله‌ای

**مثال‌ها:**
```cpp
// صحیح
validateQuestion("OP:2+3*4", error);           // true
validateQuestion("EQ:3x+6=15", error);         // true
validateQuestion("Q2:x^2-5x+6=0", error);      // true
validateQuestion("f(2):x^2+3x-1", error);      // true

// نادرست
validateQuestion("", error);                   // false - "Empty question"
validateQuestion("2+3", error);                // false - "Invalid question format"
```

### 6. validateAnswer
بررسی فرمت پاسخ.

```cpp
bool validateAnswer(const string& answer, ErrorInfo& error);
```

**فرمت‌های مجاز:**
- اعداد صحیح: `"15"`, `"-5"`
- اعداد اعشاری: `"3.14"`
- ریشه‌های Q2: `"6,-1"`
- پاسخ خاص: `"no_roots"`

**مثال‌ها:**
```cpp
// صحیح
validateAnswer("15", error);     // true
validateAnswer("-5", error);     // true
validateAnswer("3.14", error);   // true
validateAnswer("6,-1", error);   // true
validateAnswer("no_roots", error); // true

// نادرست
validateAnswer("", error);       // false - "Empty answer"
validateAnswer("abc", error);    // false - "Invalid answer format"
validateAnswer("15@", error);    // false - "Invalid characters in answer"
```

## انواع خطاها

### 1. خطاهای ورودی (INPUT_ERROR)
خطاهای مربوط به فرمت نادرست یا نامعتبر بودن داده‌های ورودی.

**مثال:**
```
INPUT ERROR: Invalid input format
Details: Expected numeric value, got "abc"
```

### 2. خطاهای محاسباتی (CALCULATION_ERROR)
خطاهای مربوط به عملیات ریاضی نامعتبر.

**مثال‌ها:**
```
CALCULATION ERROR: Division by zero
Details: Cannot divide by zero

CALCULATION ERROR: Integer overflow
Details: Result exceeds integer limits
```

### 3. خطاهای منطقی (LOGIC_ERROR)
خطاهای مربوط به منطق برنامه و شرایط نامعتبر.

**مثال:**
```
LOGIC ERROR: Invalid game state
Details: Game already finished
```

### 4. خطاهای حافظه (MEMORY_ERROR)
خطاهای مربوط به تخصیص یا دسترسی به حافظه.

**مثال:**
```
MEMORY ERROR: Array index out of bounds
Details: Index 5 is out of range [0, 4]
```

### 5. خطاهای اعتبارسنجی (VALIDATION_ERROR)
خطاهای مربوط به بررسی صحت داده‌ها.

**مثال:**
```
VALIDATION ERROR: Invalid row dimension
Details: Row dimension must be between 1 and 10
```

## توابع مدیریت خطا

### 1. handleInputError
مدیریت خطاهای ورودی.

```cpp
void handleInputError(const ErrorInfo& error);
```

**عملکرد:**
- نمایش پیام خطای ورودی
- نمایش جزئیات خطا
- خروج از برنامه در صورت خطای بحرانی

### 2. handleCalculationError
مدیریت خطاهای محاسباتی.

```cpp
void handleCalculationError(const ErrorInfo& error);
```

**عملکرد:**
- نمایش پیام خطای محاسباتی
- نمایش جزئیات خطا
- خروج از برنامه در صورت خطای بحرانی

### 3. handleMemoryError
مدیریت خطاهای حافظه.

```cpp
void handleMemoryError(const ErrorInfo& error);
```

**عملکرد:**
- نمایش پیام خطای حافظه
- نمایش جزئیات خطا
- خروج اجباری از برنامه (همیشه بحرانی)

### 4. handleLogicError
مدیریت خطاهای منطقی.

```cpp
void handleLogicError(const ErrorInfo& error);
```

**عملکرد:**
- نمایش پیام خطای منطقی
- نمایش جزئیات خطا
- خروج از برنامه در صورت خطای بحرانی

### 5. displayError
تابع اصلی نمایش خطا.

```cpp
void displayError(const ErrorInfo& error);
```

**عملکرد:**
- تشخیص نوع خطا
- فراخوانی تابع مدیریت مناسب
- مدیریت خطاهای اعتبارسنجی

## توابع کمکی

### 1. checkDivisionByZero
بررسی تقسیم بر صفر.

```cpp
bool checkDivisionByZero(double divisor, ErrorInfo& error);
```

### 2. checkOverflow
بررسی سرریز عددی.

```cpp
bool checkOverflow(long long result, ErrorInfo& error);
```

### 3. validateArrayAccess
بررسی دسترسی به آرایه.

```cpp
bool validateArrayAccess(int index, int size, ErrorInfo& error);
```

### 4. validateGameInput
بررسی جامع ورودی بازی.

```cpp
bool validateGameInput(int m, int n, int k, int t, ErrorInfo& error);
```

## استراتژی مدیریت

### 1. بررسی قبل از پردازش
- اعتبارسنجی تمام ورودی‌ها قبل از استفاده
- بررسی محدودیت‌ها و فرمت‌ها
- جلوگیری از خطاهای runtime

### 2. مدیریت Graceful
- خطاهای غیربحرانی: ادامه برنامه با نمایش هشدار
- خطاهای بحرانی: خروج کنترل شده از برنامه
- حفظ داده‌های معتبر

### 3. نمایش پیام خطای مناسب
- پیام‌های واضح و قابل فهم
- جزئیات کافی برای رفع خطا
- راهنمایی برای کاربر

### 4. ادامه یا خروج مناسب
- تصمیم‌گیری بر اساس نوع خطا
- حفظ پایداری برنامه
- تجربه کاربری بهتر

## مثال‌های کاربرد

### مثال 1: بررسی ورودی بازی
```cpp
ErrorInfo error;
if (!validateGameInput(m, n, k, t, error)) {
    displayError(error);
    return 1; // خروج با کد خطا
}
```

### مثال 2: بررسی مختصات حرکت
```cpp
ErrorInfo error;
if (!validateCoordinates(row, col, m, n, error)) {
    displayError(error);
    continue; // ادامه با حرکت بعدی
}
```

### مثال 3: بررسی محاسبات
```cpp
ErrorInfo error;
if (!checkDivisionByZero(divisor, error)) {
    displayError(error);
    return 1; // خروج در صورت خطای بحرانی
}
```

### مثال 4: بررسی دسترسی به آرایه
```cpp
ErrorInfo error;
if (!validateArrayAccess(index, size, error)) {
    displayError(error);
    return 1; // خروج در صورت خطای حافظه
}
```

## مزایای سیستم مدیریت خطا

### 1. پایداری برنامه
- جلوگیری از crash برنامه
- مدیریت کنترل شده خطاها
- حفظ داده‌های معتبر

### 2. تجربه کاربری بهتر
- پیام‌های خطای واضح
- راهنمایی برای رفع مشکل
- ادامه برنامه در صورت امکان

### 3. قابلیت نگهداری
- کد تمیز و ساختاریافته
- تشخیص آسان مشکلات
- توسعه آسان‌تر

### 4. امنیت
- جلوگیری از ورودی‌های مخرب
- محافظت از حافظه
- کنترل دسترسی‌ها

---
این سیستم مدیریت خطا تضمین می‌کند که برنامه ریاضی در تمام شرایط پایدار و قابل اعتماد باشد و تجربه کاربری بهتری فراهم کند. 