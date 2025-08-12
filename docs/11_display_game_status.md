# بخش 11: تابع نمایش وضعیت بازی

## هدف
نمایش وضعیت فعلی بازی و پیام‌های مناسب به کاربر با فرمت یکسان و خوانا.

## توابع اصلی

### 1. displayGameStatus
تابع اصلی برای نمایش وضعیت کامل بازی.

```cpp
void displayGameStatus(int score, bool gameOver, int lastRow = -1, int lastCol = -1, 
                      const string& lastAnswer = "", bool lastCorrect = false);
```

**پارامترها:**
- `score`: امتیاز فعلی بازیکن
- `gameOver`: وضعیت پایان بازی
- `lastRow, lastCol`: مختصات آخرین حرکت (اختیاری)
- `lastAnswer`: پاسخ آخرین حرکت (اختیاری)
- `lastCorrect`: صحت پاسخ آخرین حرکت (اختیاری)

### 2. displayScore
نمایش امتیاز فعلی بازیکن.

```cpp
void displayScore(int score);
```

**خروجی:** `Score: X`

### 3. displayMove
نمایش آخرین حرکت با جزئیات پاسخ.

```cpp
void displayMove(int row, int col, const string& answer, bool isCorrect);
```

**خروجی:** `Move: (row,col) - Answer: correct/incorrect`

### 4. displayGameOver
نمایش پیام پایان بازی.

```cpp
void displayGameOver();
```

**خروجی:** `Game Over!`

### 5. displayResult
نمایش نتیجه نهایی بازی.

```cpp
void displayResult(int finalScore, bool gameWon);
```

**خروجی:** 
- `Final Score: X`
- `Game Won!` یا `Game Over!`

## فرمت‌های نمایش

### امتیاز
```
Score: 5
Score: 0
Score: 100
```

### پایان بازی
```
Game Over!
```

### حرکت
```
Move: (1,2) - Answer: correct
Move: (0,0) - Answer: incorrect
Move: (3,4) - Answer: correct
```

### وضعیت بازی
```
Game Status: Playing
Game Status: Game Over
```

### وضعیت کامل
```
=== Game Status ===
Score: 10
Game Status: Playing
Move: (2,3) - Answer: correct
==================
```

## انواع پیام‌ها

### 1. پیام‌های موفقیت
```cpp
void displaySuccess(const string& message);
```
**مثال:** `SUCCESS: Correct answer!`

### 2. پیام‌های خطا
```cpp
void displayError(const string& message);
```
**مثال:** `ERROR: Invalid coordinates`

### 3. پیام‌های هشدار
```cpp
void displayWarning(const string& message);
```
**مثال:** `WARNING: Low score`

### 4. پیام‌های اطلاعاتی
```cpp
void displayInfo(const string& message);
```
**مثال:** `INFO: Game started`

## توابع کمکی

### 1. displaySeparator
نمایش خط جداکننده برای خوانایی بهتر.

```cpp
void displaySeparator();
```

**خروجی:** `----------------------------------------`

### 2. displaySection
نمایش عنوان بخش با فرمت استاندارد.

```cpp
void displaySection(const string& title);
```

**خروجی:** `=== Title ===`

### 3. displayGameSummary
نمایش خلاصه کامل بازی شامل آمار و دقت.

```cpp
void displayGameSummary(int totalMoves, int correctAnswers, int score, bool gameWon);
```

**خروجی:**
```
=== Game Summary ===
Total Moves: 10
Correct Answers: 8
Accuracy: 80%
Score: 8
Final Score: 8
Game Won!
----------------------------------------
```

## مثال‌های خروجی

### مثال 1: بازی در حال اجرا
```
=== Game Status ===
Score: 5
Game Status: Playing
Move: (1,2) - Answer: correct
==================
```

### مثال 2: پایان بازی (برد)
```
=== Game Summary ===
Total Moves: 8
Correct Answers: 7
Accuracy: 87.5%
Score: 7
Final Score: 7
Game Won!
----------------------------------------
```

### مثال 3: پایان بازی (باخت)
```
=== Game Status ===
Score: 3
Game Status: Game Over
Move: (2,1) - Answer: incorrect
Game Over!
==================
```

### مثال 4: پیام‌های مختلف
```
SUCCESS: Correct answer!
ERROR: Invalid coordinates
WARNING: Low score
INFO: Game started
```

## مدیریت خطاها

### بررسی پارامترها
- مختصات منفی یا خارج از محدوده
- رشته‌های خالی برای پاسخ
- مقادیر نامعتبر برای امتیاز

### نمایش خطاها
- استفاده از `displayError` برای خطاهای ورودی
- استفاده از `displayWarning` برای هشدارها
- نمایش پیام‌های واضح و مفید

## تنظیمات نمایش

### فرمت یکسان
- استفاده از الگوهای ثابت برای تمام پیام‌ها
- فاصله‌گذاری مناسب بین بخش‌ها
- استفاده از جداکننده‌ها برای خوانایی

### مدیریت فاصله‌ها
- خطوط جدید مناسب
- فاصله بین بخش‌های مختلف
- تراز کردن متن‌ها

### نمایش واضح
- استفاده از کاراکترهای خاص برای تاکید
- رنگ‌بندی منطقی (در صورت پشتیبانی)
- خوانایی بالا در کنسول

## کاربرد در پروژه

### در حلقه اصلی بازی
```cpp
// بعد از هر حرکت
displayGameStatus(currentScore, gameOver, row, col, userAnswer, isCorrect);

// در صورت برخورد با مین
displayWarning("Mine hit!");
displayGameOver();
```

### در پایان بازی
```cpp
// نمایش خلاصه نهایی
displayGameSummary(totalMoves, correctAnswers, finalScore, gameWon);
```

---