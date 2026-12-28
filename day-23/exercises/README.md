# Day 23 — Independent Exercises

Complete these exercises independently. Keep the deliberately defective examples separate from corrected production code.

1. Compile a C program with and without `-g`. Explain the difference.
2. Set three breakpoints in a program and investigate execution.
3. Use `next` and `step` and explain their difference.
4. Use `print` and `info locals` to inspect program state.
5. Use `backtrace` to investigate a nested function call.
6. Add assertions to a stock-management function.
7. Demonstrate why assertions should not replace user-input validation.
8. Create an out-of-bounds memory access and detect it with AddressSanitizer.
9. Create a use-after-free defect and investigate the sanitizer report.
10. Create signed integer overflow and investigate it with UndefinedBehaviorSanitizer.
11. Correct a logical error using GDB and source-code inspection.
12. Compile a small program using both AddressSanitizer and UndefinedBehaviorSanitizer.

## Suggested commands

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -O0 gdb_debugging.c -o gdb_debugging.exe
gdb ./gdb_debugging.exe
```

For memory defects:

```bash
gcc -std=c17 -g -O0 -fsanitize=address out_of_bounds.c -o out_of_bounds.exe
gcc -std=c17 -g -O0 -fsanitize=undefined signed_overflow.c -o signed_overflow.exe
```

For combined checks:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined source.c -o checked.exe
```

Sanitizer support depends on the compiler distribution and platform.

## Submission checklist

- [ ] Commands and compiler version recorded.
- [ ] GDB breakpoints and variable inspection demonstrated.
- [ ] Defects identified and explained.
- [ ] Corrected program behaviour verified.
- [ ] Sanitizer reports inspected.
- [ ] Assertions used for internal assumptions, not external input validation.
