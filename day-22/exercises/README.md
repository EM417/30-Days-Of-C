# Day 22 — Independent Exercises

Complete these exercises by writing, compiling, and running your own programs.

1. **Compilation stages:** Use `-E`, `-S`, and `-c` on a small program. Identify the output from each command.
2. **Separate compilation:** Compile `main.c` and `math_utils.c` independently, then link their object files.
3. **Missing implementation:** Omit `math_utils.c` from the link command. Observe the error and explain why it occurs.
4. **Header dependency:** Change a function declaration in a header and update its implementation and caller to match.
5. **Compiler warnings:** Compile a deliberately imperfect program with `-Wall -Wextra -Wpedantic`. Fix the warnings.
6. **Multiple modules:** Add `product.c` and `product.h` with functions to initialize and display a product.
7. **Makefile:** Write a Makefile that builds your multi-file program.
8. **Incremental build:** Build the program, change one source file, and observe which object files are rebuilt.
9. **Clean target:** Add and test a `clean` target.
10. **Build diagnosis:** Deliberately create one missing-symbol error and one missing-header error. Diagnose and fix each.

## Submission checklist

- [ ] Each program compiles with C17 and useful warnings enabled.
- [ ] Normal output has been checked.
- [ ] Compilation and linking commands are recorded.
- [ ] Makefile targets and prerequisites are understood.
- [ ] Incremental rebuild behaviour has been tested.
- [ ] Generated files can be removed with the clean target.
- [ ] You can explain each error you deliberately introduced.
