# Quera – Off With His Head! (Bonus) (گردنش را بزنید! – امتیازی)

[English](#english) | [فارسی](#فارسی)

---

## English

### Problem

In the Queen of Hearts' croquet game there are `N` balls numbered `1..N` and `N − 1` gates in a row. Each gate has a sign, `<` or `>`. An order of the balls is valid if, for every gate `i`, the ball before it and the ball after it satisfy that gate's sign. For example, `<` means `p_i < p_{i+1}`.

Alice wants to know exactly how many valid orders there are. In other words, count the permutations of `1..N` that match a given pattern of `<` and `>`.

**Input**
- Line 1: `N`, the number of balls.
- Line 2: a string of length `N − 1` made of `<` and `>`.

Constraints: `2 ≤ N ≤ 3000`.

**Output**
- The number of valid orders, modulo `10^9 + 7`.

**Limits:** 1 s, 256 MB.

### Example

Input:
```
4
<><
```
Output:
```
5
```
The valid orders are `(1,3,2,4)`, `(1,4,2,3)`, `(2,3,1,4)`, `(2,4,1,3)` and `(3,4,1,2)`.

### Solution idea

Only the **relative order** of the values placed so far matters. Let `ways[j]` be the number of valid arrangements of the first `i` positions where the last value is the `j`-th smallest of those `i` values.

When a new value is appended and becomes the `j`-th smallest among `i + 1` values, every old value with rank `≥ j` shifts up by one. So:

- gate `<`: the previous last value had rank `< j`:
  `next[j] = ways[1] + ... + ways[j − 1]`
- gate `>`: the previous last value had rank `≥ j`:
  `next[j] = ways[j] + ... + ways[i]`

With prefix sums, each step costs `O(i)`. Start with `ways[1] = 1`. The answer is `ways[1] + ... + ways[N]`.

### Complexity

- Time: `O(N²)`, about `9·10^6` steps for `N = 3000`
- Memory: `O(N)`

### Why `long long`

Sums are taken modulo `10^9 + 7`. Adding two values below the modulus can reach about `2·10^9`, which overflows a 32-bit `int`, so `long long` is used.

### Build and run

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```

---

## فارسی

[English](#english)

### صورت مسئله

در بازی کروکت ملکه‌ی قلب‌ها، `N` توپ با شماره‌های `1` تا `N` و `N − 1` دروازه در یک ردیف داریم. هر دروازه یک علامت `<` یا `>` دارد. یک ترتیب از توپ‌ها معتبر است اگر برای هر دروازه‌ی `i`، توپ قبل و بعد از آن شرط علامت دروازه را برآورده کنند. مثلاً `<` یعنی `p_i < p_{i+1}`.

آلیس می‌خواهد بداند دقیقاً چند ترتیب معتبر وجود دارد. به بیان دیگر، تعداد جایگشت‌های `1` تا `N` را بشمارید که با الگوی داده‌شده‌ی `<` و `>` می‌خوانند.

**ورودی**
- خط اول: `N`، تعداد توپ‌ها.
- خط دوم: رشته‌ای به طول `N − 1` از `<` و `>`.

محدودیت‌ها: `2 ≤ N ≤ 3000`.

**خروجی**
- تعداد ترتیب‌های معتبر به پیمانه‌ی `10^9 + 7`.

**محدودیت‌ها:** ۱ ثانیه، ۲۵۶ مگابایت.

### مثال

ورودی:
```
4
<><
```
خروجی:
```
5
```
ترتیب‌های معتبر عبارت‌اند از `(1,3,2,4)`، `(1,4,2,3)`، `(2,3,1,4)`، `(2,4,1,3)` و `(3,4,1,2)`.

### ایده‌ی حل

فقط **ترتیب نسبی** مقدارهایی که تا الان گذاشته شده‌اند مهم است. فرض کنید `ways[j]` تعداد چینش‌های معتبر برای `i` جایگاه اول باشد، به شرطی که آخرین مقدار `j`-امین کوچک‌ترین مقدار بین آن `i` مقدار باشد.

وقتی یک مقدار جدید اضافه می‌شود و بین `i + 1` مقدار، `j`-امین کوچک‌ترین می‌شود، رتبه‌ی همه‌ی مقدارهای قبلی که رتبه‌شان `≥ j` بود یکی بالا می‌رود. پس:

- دروازه‌ی `<`: آخرین مقدار قبلی رتبه‌ی `< j` داشته:
  `next[j] = ways[1] + ... + ways[j − 1]`
- دروازه‌ی `>`: آخرین مقدار قبلی رتبه‌ی `≥ j` داشته:
  `next[j] = ways[j] + ... + ways[i]`

با جمع پیشوندی، هر قدم `O(i)` هزینه دارد. شروع با `ways[1] = 1` است و جواب `ways[1] + ... + ways[N]` است.

### پیچیدگی

- زمان: `O(N²)`، یعنی حدود `9·10^6` قدم برای `N = 3000`
- حافظه: `O(N)`

### چرا `long long`

جمع‌ها به پیمانه‌ی `10^9 + 7` گرفته می‌شوند. جمع دو مقدار کمتر از پیمانه تا حدود `2·10^9` می‌رسد که از `int` سی‌ودو بیتی سرریز می‌کند، پس از `long long` استفاده شده.

### کامپایل و اجرا

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```
