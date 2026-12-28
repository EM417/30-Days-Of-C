# Day 27 — Independent Exercises

Complete these without copying the reference implementation. Test each program with normal, boundary, and invalid inputs.

## Date and time

1. Print the current local date in `YYYY-MM-DD` format.
2. Print the current local time in 12-hour format with an AM/PM marker.
3. Display the current UTC date and compare it with local time.
4. Ask the user for a number of seconds and convert it into hours, minutes, and seconds.
5. Record two timestamps and report the elapsed calendar time using `difftime()`.
6. Explain why `time()` is not a reliable high-resolution stopwatch.

## Statistics

7. Write a function that calculates the mean of an integer array.
8. Implement median for both odd and even dataset sizes without modifying the original array.
9. Extend the mode program to report every tied mode.
10. Find minimum and maximum in one traversal.
11. Calculate population variance and standard deviation.
12. Modify the variance calculation to implement sample variance. Reject datasets with fewer than two values.
13. Test your functions with a single value, repeated values, an already sorted dataset, a reverse-sorted dataset, and values with no repeated mode.
14. Integrate the statistical functions into the Inventory Management System and explain what the results tell an operator.

## Required test cases

- Empty input must be rejected.
- A one-element dataset must produce a valid mean, median, minimum, maximum, and zero population variance.
- Even and odd dataset sizes must produce correct medians.
- Multiple modes must all be reported.
- A dataset where every value occurs once must report no mode.
- Negative inventory quantities must be rejected.
- Allocation failure must not cause an invalid memory access.

## Submission

For each exercise, include source code and a short note describing the test cases and observed results. Do not mark an exercise complete merely because it compiles.
