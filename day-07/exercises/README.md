# Day 7 — Independent Exercises

Complete these exercises without copying the guided program. Use C17 and compile with warnings enabled.

## Exercises

1. **Greeting function:** Create a function named `display_greeting()` that prints a welcome message. Call it from `main()`.
2. **Addition function:** Create `int add(int a, int b)` that returns the sum of two integers.
3. **Maximum function:** Create `int find_max(int a, int b)` that returns the larger integer. If they are equal, return either value.
4. **Even-number checker:** Create `int is_even(int number)` that returns 1 when the number is even and 0 otherwise.
5. **Inventory value:** Create `double calculate_value(int quantity, double price)` that returns the total inventory value.
6. **Stock validation:** Create `int is_valid_stock(int quantity)` that accepts values from 0 to 1000 inclusive.
7. **Stock classification:** Create `void display_stock_status(int quantity)` that prints the correct stock classification.
8. **Modular inventory program:** Rebuild the Day 6 inventory processor using separate functions for validation, stock classification, and summary display.

## Additional challenge

Create a program with these function interfaces:

```c
int is_valid_product_count(int count);

int is_valid_quantity(int quantity);

int calculate_total(int previous_total, int quantity);

void display_stock_status(int quantity);

void display_summary(int product_count, int total_quantity);
```

Use these functions to process 10 products. Do not use arrays yet; arrays are introduced on Day 8.

## Testing requirements

For each function:

- Test ordinary inputs.
- Test boundary inputs.
- Test invalid inputs where relevant.
- Confirm the return value or displayed output.
- Explain the purpose of each parameter and the return type.

Compile with warnings enabled:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic your_file.c -o your_file.exe
```

A program is not complete merely because it compiles. Confirm that its behavior matches the requirements.
