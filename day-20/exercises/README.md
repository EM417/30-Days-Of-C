# Day 20 — Independent Exercises

Complete these exercises in order. For each one, preserve your source file, exact build command, and a short note describing what you learned.

## Exercise 1 — Create a file

Create a text file and write your name into it. Check every file operation that can report failure.

## Exercise 2 — Read a file

Open the file from Exercise 1 for reading and display its contents.

## Exercise 3 — Append

Append a new line without deleting the existing contents. Run the program more than once and inspect the file.

## Exercise 4 — Compare modes

Explain the difference between opening a file with "w" and "a". Demonstrate both modes and record what happens to existing content.

## Exercise 5 — Write formatted values

Write five integers to a file using fprintf().

## Exercise 6 — Read formatted values

Read the five integers using fscanf(). Check the conversion count and distinguish normal end-of-file from malformed input or a read error.

## Exercise 7 — Read lines

Use fgets() to read a text file line by line. Explain why its buffer size matters.

## Exercise 8 — Missing file

Attempt to open a file that does not exist. Handle the failure using perror().

## Exercise 9 — Save one product

Define a product record and write its fields to a text file. Document the format you chose.

## Exercise 10 — Load multiple products

Load multiple records into an array. Validate each record and ensure you never write beyond the array capacity.

## Exercise 11 — Corrupt input

Edit the saved file so that one record is incomplete or contains invalid values. Confirm that your loader reports failure rather than silently accepting the record.

## Exercise 12 — Persistence round trip

Save multiple products, terminate the program, run it again, and demonstrate that the records are restored.

## Submission evidence

- Source files for each exercise.
- Exact compiler commands.
- Example input files and resulting output.
- A short explanation of any errors encountered and how you diagnosed them.
