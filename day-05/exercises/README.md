# Day 5 — Independent Exercises

Complete these exercises without copying the guided lab. Use C17 and compile with warnings enabled.

## Exercises

1. **Positive, negative, or zero:** Read an integer and report whether it is positive, negative, or zero.
2. **Even or odd:** Read an integer and use the remainder operator (`%`) to determine whether it is even or odd.
3. **Compare two integers:** Read two integers and report which is larger, or whether they are equal.
4. **Age eligibility:** Read an age and report whether the person is under 18 or 18 and above.
5. **Product quantity validation:** Read a quantity and accept it only when it is between 0 and 1000 inclusive. Reject values outside that range.
6. **Extended stock classification:** Classify quantities using these rules: 0 = out of stock; 1–4 = critical; 5–10 = low; 11–50 = normal; above 50 = high stock. Reject negative values.
7. **Sale approval:** Read available stock and requested quantity. Approve only when stock is greater than zero, requested quantity is greater than zero, and requested quantity does not exceed available stock.
8. **Inventory menu:** Use `switch` to handle these choices: 1 = Add product, 2 = View products, 3 = Update stock, 4 = Delete product, 5 = Exit. Print an invalid-choice message for any other value.

## Testing requirements

For every exercise:

- Test at least one ordinary valid input.
- Test invalid input or values outside the permitted range where relevant.
- Test boundary values (for example, -1, 0, and 1 around a lower boundary).
- Record the input and observed output.
- Compile with warnings enabled:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic your_file.c -o your_file.exe
```

Do not mark an exercise complete merely because the program compiles. Confirm that its behavior matches the requirements.
