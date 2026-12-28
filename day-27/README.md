# Day 27 — Date/Time and Statistical Computations

## Learning objectives

By the end of this day, you should be able to:

- Read the current calendar time using the C standard library.
- Understand `time_t` and convert a timestamp into calendar fields.
- Format dates and times with `strftime`.
- Calculate elapsed time with `difftime` and distinguish it from calendar-time formatting.
- Calculate mean, median, mode, minimum, maximum, population variance, and population standard deviation.
- Apply these operations to inventory quantities and interpret the results.

## 1. Date and time in C

C provides date/time facilities through:

```c
#include <time.h>
```

### 1.1 `time_t` and `time()`

`time_t` is an implementation-defined arithmetic type used to represent calendar time. Many systems represent it as seconds from an epoch, but portable C code should not assume a particular representation.

`time(NULL)` obtains the current calendar time. It returns `(time_t)-1` if the time is unavailable.

See [current_time.c](examples/current_time.c).

### 1.2 Convert a timestamp

`localtime()` converts a timestamp into local calendar fields in a `struct tm`. `gmtime()` converts it to UTC fields.

Important `struct tm` fields:

- `tm_year`: years since 1900.
- `tm_mon`: months from 0 to 11.
- `tm_mday`: day of month, 1 to 31.
- `tm_hour`, `tm_min`, `tm_sec`: time fields.
- `tm_wday`: weekday, Sunday is 0.
- `tm_yday`: day of year, 0 to 365.
- `tm_isdst`: daylight-saving-time status; negative means unknown.

The pointers returned by `localtime()` and `gmtime()` may refer to shared static storage. A later call can overwrite earlier results. Copy the returned structure if you need to preserve it. These functions also have portability and thread-safety limitations.

See [timestamp_conversion.c](examples/timestamp_conversion.c).

### 1.3 Format a date

Use `strftime()` to format calendar fields into a character buffer. It returns the number of characters written, excluding the terminating null character. A return value of zero means the result did not fit or the formatted result was empty.

Common format specifiers:

| Specifier | Meaning |
|---|---|
| `%Y` | Four-digit year |
| `%m` | Month |
| `%d` | Day of month |
| `%H` | Hour, 24-hour clock |
| `%M` | Minute |
| `%S` | Second |
| `%a` | Abbreviated weekday |
| `%b` | Abbreviated month |

See [date_formatting.c](examples/date_formatting.c).

### 1.4 Calendar time versus elapsed time

Calendar time answers questions such as “What date and time is it?” Elapsed time answers “How much time passed between two timestamps?”

Use `difftime(end, start)` to calculate the difference between two `time_t` values. It returns a `double`.

Do not use `time()` as a high-resolution or monotonic stopwatch. The system calendar clock can be adjusted. Day 26 introduced `clock()`, which measures processor time, not ordinary wall-clock elapsed time. Monotonic wall-clock timers are platform-specific and can be studied later.

See [time_difference.c](examples/time_difference.c).

## 2. Statistical computations

Statistics help summarize a collection of values. For this lesson, inventory quantities are non-negative integers.

Use a non-empty array for the calculations below. Functions should validate their pointers and counts, or clearly document their preconditions.

### 2.1 Mean

The mean (average) is the sum of all values divided by the number of values:

\[
\text{mean} = \frac{\sum_{i=1}^{n}x_i}{n}
\]

Use a floating-point result because the average may not be an integer. See [mean.c](examples/mean.c).

### 2.2 Median

The median is the middle value after sorting the data.

- Odd number of values: select the middle value.
- Even number of values: average the two middle values.

Sorting is required. The example uses `qsort()` and a comparator that avoids subtraction-based overflow. See [median.c](examples/median.c).

### 2.3 Mode

The mode is the value that occurs most frequently. A dataset can have one mode, multiple modes, or no repeated value. The example reports all values tied for the highest frequency and reports no mode when every value occurs once. See [mode.c](examples/mode.c).

### 2.4 Minimum and maximum

- Minimum: smallest value in the dataset.
- Maximum: largest value in the dataset.

See [min_max.c](examples/min_max.c).

### 2.5 Population variance and standard deviation

Population variance measures the average squared distance from the population mean:

\[
\sigma^2 = \frac{\sum_{i=1}^{n}(x_i-\mu)^2}{n}
\]

Population standard deviation is the square root of population variance:

\[
\sigma = \sqrt{\sigma^2}
\]

This lesson uses **population** variance, dividing by \(n\). Sample variance instead divides by \(n-1\). See [variance.c](examples/variance.c) and [standard_deviation.c](examples/standard_deviation.c).

The two-pass calculation shown here is suitable for learning. For very large or numerically difficult datasets, algorithms such as Welford's online method can improve numerical stability.

## 3. Worked dataset

Consider these inventory quantities:

`10, 20, 20, 30, 40, 50, 50, 50, 60`

| Statistic | Result |
|---|---:|
| Count | 9 |
| Total | 330 |
| Mean | 36.6667 |
| Median | 40 |
| Mode | 50 |
| Minimum | 10 |
| Maximum | 60 |
| Population variance | 255.5556 |
| Population standard deviation | 15.9861 |

## 4. Practical lab — Inventory Statistics Engine

Build a program that accepts a collection of product quantities and reports:

1. Number of products and total quantity.
2. Mean, median, and mode.
3. Minimum and maximum quantity.
4. Population variance and standard deviation.

Requirements:

- Reject an empty dataset.
- Validate each quantity as a non-negative integer.
- Keep the original quantity array unchanged when calculating the median.
- Explain how ties are handled by the mode calculation.
- Handle allocation and input failures.
- Clearly label population variance and standard deviation.

A complete reference implementation is provided in [inventory_statistics.c](examples/inventory_statistics.c). Study it, compile it, run it with different datasets, and then implement your own version without copying.

## 5. Build and run

Compile a single example with GCC:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow examples/current_time.c -o current_time
```

For the standard-deviation example, link the math library on toolchains that require it:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic examples/standard_deviation.c -o standard_deviation -lm
```

On MinGW toolchains, `-lm` is often unnecessary. Follow the requirements of your installed compiler.

## 6. Exercises

Complete the independent exercises in [exercises/README.md](exercises/README.md).

## 7. Capstone connection

The Inventory Management System can use date/time fields to record when records are created or updated. Statistical summaries can help an operator understand stock distribution, identify unusually high or low quantities, and plan replenishment. A timestamp should be stored with a clearly defined representation and timezone policy; do not confuse a formatted display string with a durable timestamp.

## 8. Assessment checklist

- [ ] I can explain what `time_t` represents without assuming its exact underlying type.
- [ ] I can obtain and validate the current time.
- [ ] I can convert and format local calendar time.
- [ ] I understand the limitations of `localtime()` and `gmtime()`.
- [ ] I can distinguish calendar time, processor time, and elapsed time.
- [ ] I can calculate mean, median, mode, minimum, and maximum.
- [ ] I can distinguish population variance from sample variance.
- [ ] I can validate empty datasets and handle allocation/input failures.
- [ ] I can explain what each statistic tells an inventory operator.

## Deliverables

- The ten focused examples in `examples/`.
- The Inventory Statistics Engine reference implementation.
- Completed independent exercises.
- A short note explaining the results of at least three test datasets.

---

## Lesson navigation

[← Day 26](../day-26/README.md) · [Day 28 →](../day-28/README.md)
