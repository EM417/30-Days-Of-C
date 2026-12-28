# Day 9 — Independent Exercises

Complete these without copying the guided program. Use C17 and compile with warnings enabled.

## Exercises

1. **Character declaration:** Declare a character variable and display it.
2. **String declaration:** Create a string containing your favourite programming language and display it.
3. **String length:** Use \`strlen()\` to determine the length of a product name.
4. **String comparison:** Compare two product names using \`strcmp()\`.
5. **String copying:** Copy one product name into another character array using \`strcpy()\`.
6. **String concatenation:** Combine a product brand and model name using \`strcat()\`.
7. **Character conversion:** Convert a lowercase string into uppercase using \`toupper()\`.
8. **Character counting:** Write a function that counts the number of characters in a string without using \`strlen()\`.

## Additional challenge — Product Registry Extension

Extend the guided application to:

- Register product names and quantities.
- Search for a product by exact name.
- Display the product's quantity when found.
- Count how many product names contain a particular character.
- Display the longest product name.
- Reject empty product names.

Do not use structures yet. Structures are introduced on Day 10.

## Testing requirements

- Test names containing spaces.
- Test an empty name.
- Test a name at the maximum supported length.
- Test an overlong name and confirm it is rejected rather than silently accepted as a complete name.
- Test a successful search and a search that finds no match.
- Test names that differ only in letter case; remember that \`strcmp()\` is case-sensitive.
- Check that destination arrays have enough capacity before using \`strcpy()\` or \`strcat()\`.
- Confirm that all strings passed to string functions are null-terminated.

Compile with warnings enabled:

\`\`\`powershell
gcc -std=c17 -Wall -Wextra -Wpedantic your_file.c -o your_file.exe
\`\`\`

A program is not complete merely because it compiles. Confirm that its behavior matches the requirements.
