# Day 8 — Independent Exercises

Complete these without copying the guided lab. Use C17 and compile with warnings enabled.

## Exercises

1. **Array declaration:** Create an integer array containing the quantities of six products.
2. **Array modification:** Change the third element and display the updated array.
3. **Array traversal:** Use a \`for\` loop to display every element.
4. **Total calculation:** Write a program that calculates the sum of all elements.
5. **Average calculation:** Calculate the average of an array of ten integers.
6. **Maximum and minimum:** Find both the highest and lowest values in an array.
7. **Array function:** Create a function that receives an integer array and its size, then displays all elements.
8. **Inventory analysis:** Create a program that stores product quantities and reports the total, average, highest quantity, and lowest quantity.

## Additional challenge

Build an inventory analysis program that:

- Accepts up to 100 products.
- Stores their quantities in an array.
- Counts how many products have zero stock.
- Counts how many have fewer than five units.
- Calculates the total inventory.
- Identifies the product index with the highest quantity.

Do not use structures yet. Structures are introduced on Day 10.

## Testing requirements

For each program:

- Test arrays containing one element and multiple elements.
- Test zero and boundary quantity values where relevant.
- Confirm that traversal visits every valid index exactly once.
- Check that totals, averages, minimums, and maximums are correct.
- Ensure no array access uses an invalid index.
- Explain why an array's size is passed separately to a function.

Compile with warnings enabled:

\`\`\`powershell
gcc -std=c17 -Wall -Wextra -Wpedantic your_file.c -o your_file.exe
\`\`\`

A program is not complete merely because it compiles. Confirm that its behavior matches the requirements.
