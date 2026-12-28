# Day 20 — File I/O and Data Persistence

**Phase:** IV — Software Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Capstone connection:** Make inventory records survive after the application terminates.

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain file input/output (File I/O) and persistent storage.
2. Explain the role of FILE and file streams.
3. Open and close files with fopen() and fclose().
4. Write formatted data with fprintf() and read it with fscanf().
5. Read and write characters and lines with fgetc(), fputc(), fgets(), and fputs().
6. Distinguish file modes such as "r", "w", and "a".
7. Detect file-opening and stream errors.
8. Save and reload inventory records.
9. Separate storage operations from product-management logic.

## 1. What is persistence?

A program commonly keeps its working data in memory while it runs. When the program terminates, ordinary in-memory data is no longer available to the next execution.

**Persistence** means storing data in a form that can be retrieved later. In this lesson, we use files as persistent storage.

For example, our inventory application might contain:

| ID | Product | Quantity |
|---:|---|---:|
| 101 | Laptop | 15 |
| 102 | Keyboard | 30 |
| 103 | Mouse | 45 |

To make these records available next time, we must save them before the program exits and load them during a later run.

## 2. Files and streams in C

C provides file operations through the standard input/output library:

    #include <stdio.h>

The FILE type represents a stream associated with an input or output source. We normally work with a file through a pointer:

    FILE *file;

A stream is the interface C uses to perform input and output.

## 3. Opening and closing files

Use fopen() to open a file:

    FILE *file = fopen("products.txt", "w");

The first argument is the path or filename. The second argument is the mode.

Always check whether opening succeeded. If it fails, fopen() returns NULL.

    #include <stdio.h>

    int main(void)
    {
        FILE *file = fopen("products.txt", "w");

        if (file == NULL) {
            perror("Could not open products.txt");
            return 1;
        }

        puts("File opened successfully.");

        if (fclose(file) == EOF) {
            perror("Could not close products.txt");
            return 1;
        }

        return 0;
    }

fclose() closes the stream. For output streams, it also flushes buffered output as part of normal closure. Check its return value because an output error can be reported during closing.

## 4. File opening modes

| Mode | Meaning |
|---|---|
| "r" | Open an existing file for reading |
| "w" | Open for writing; create the file or truncate an existing file |
| "a" | Open for appending; create the file if it does not exist |
| "r+" | Open an existing file for reading and writing |
| "w+" | Open for reading and writing; create or truncate |
| "a+" | Open for reading and appending; create if absent |

The difference between "w" and "a" is critical. Opening an existing inventory file with "w" destroys its previous contents. Use "a" when you intend to add output at the end.

## 5. Writing formatted data with fprintf()

fprintf() works like printf(), but writes to a specified stream.

    #include <stdio.h>

    int main(void)
    {
        FILE *file = fopen("products.txt", "w");

        if (file == NULL) {
            perror("fopen");
            return 1;
        }

        if (fprintf(file, "101 Laptop 15\n") < 0 ||
            fprintf(file, "102 Keyboard 30\n") < 0) {
            perror("fprintf");
            fclose(file);
            return 1;
        }

        if (fclose(file) == EOF) {
            perror("fclose");
            return 1;
        }

        return 0;
    }

The output file contains two text records. This introductory format uses product names without spaces so that the fields can be read with a simple formatted conversion.

## 6. Reading formatted data with fscanf()

fscanf() reads formatted input from a stream.

    #include <stdio.h>

    int main(void)
    {
        FILE *file = fopen("products.txt", "r");

        if (file == NULL) {
            perror("fopen");
            return 1;
        }

        int id;
        char name[50];
        int quantity;
        int fields;

        while ((fields = fscanf(file, "%d %49s %d",
                                &id, name, &quantity)) == 3) {
            printf("%d %s %d\n", id, name, quantity);
        }

        if (fields != EOF || ferror(file)) {
            fprintf(stderr, "Invalid record or file read error.\n");
            fclose(file);
            return 1;
        }

        if (fclose(file) == EOF) {
            perror("fclose");
            return 1;
        }

        return 0;
    }

The return value of fscanf() is the number of input items successfully assigned. Here, the loop continues only when all three fields were read.

The width %49s limits the number of characters stored in the 50-character array, leaving room for the null terminator. However, %s stops at whitespace, so this simple record format does not support product names containing spaces.

## 7. Character and line-based operations

C also provides functions for individual characters and strings:

| Function | Purpose |
|---|---|
| fgetc() | Read one character from a stream |
| fputc() | Write one character to a stream |
| fgets() | Read at most a bounded number of characters into a buffer |
| fputs() | Write a string to a stream |

Example writing lines:

    #include <stdio.h>

    int main(void)
    {
        FILE *file = fopen("notes.txt", "w");

        if (file == NULL) {
            perror("fopen");
            return 1;
        }

        if (fputs("Learning file handling in C.\n", file) == EOF ||
            fputs("Our inventory will become persistent.\n", file) == EOF) {
            perror("fputs");
            fclose(file);
            return 1;
        }

        if (fclose(file) == EOF) {
            perror("fclose");
            return 1;
        }

        return 0;
    }

Example reading lines:

    #include <stdio.h>

    int main(void)
    {
        FILE *file = fopen("notes.txt", "r");

        if (file == NULL) {
            perror("fopen");
            return 1;
        }

        char line[100];

        while (fgets(line, sizeof line, file) != NULL) {
            printf("%s", line);
        }

        if (ferror(file)) {
            perror("fgets");
            fclose(file);
            return 1;
        }

        if (fclose(file) == EOF) {
            perror("fclose");
            return 1;
        }

        return 0;
    }

fgets() reads at most one fewer character than the buffer size and null-terminates the string when it succeeds. It may retain the newline if that newline fits in the buffer.

## 8. Detecting file errors

File operations can fail because a file is missing, permissions are insufficient, storage is unavailable, or an I/O operation fails.

| Function | Purpose |
|---|---|
| perror() | Prints a message based on the current errno |
| feof() | Tests whether the end-of-file indicator is set |
| ferror() | Tests whether the stream error indicator is set |
| clearerr() | Clears the end-of-file and error indicators |

Example:

    #include <stdio.h>

    int main(void)
    {
        FILE *file = fopen("missing.txt", "r");

        if (file == NULL) {
            perror("File opening failed");
            return 1;
        }

        fclose(file);
        return 0;
    }

Do not use feof() as the condition for a reading loop. Test the actual read operation first. After it stops, use ferror() to detect an I/O error where appropriate.

## 9. Guided lab — persistent inventory

Our inventory application needs two storage operations:

1. Save the current product records.
2. Load saved records when the application starts.

The proposed module boundary is:

    inventory_app/
    ├── main.c
    ├── product.h
    ├── product.c
    ├── storage.h
    └── storage.c

The storage module will expose an interface similar to:

    int save_products(const char *filename,
                      const struct Product products[],
                      int count);

    int load_products(const char *filename,
                      struct Product products[],
                      int capacity);

The examples in examples/persistent_inventory/ provide a complete small implementation of this boundary.

### Record format and limitations

The introductory implementation stores one product per line in this form:

    101 15 Laptop
    102 30 Keyboard

The fields are ID, quantity, and a single-word product name. This is deliberately simple so we can focus on file streams and persistence. It does not yet support names containing spaces, escaping, or a versioned file format. The loader validates each record and refuses to write beyond the caller-provided capacity. If a record is malformed or the file cannot be read, it reports failure. The caller should not treat a failed load as a complete inventory.

## 10. Independent exercises

Complete these in order:

1. Create a file and write your name into it.
2. Read the file and display its contents.
3. Append a new line without deleting existing contents.
4. Explain the difference between "w" and "a".
5. Write five integers to a file using fprintf().
6. Read those integers using fscanf().
7. Use fgets() to read a text file line by line.
8. Handle a missing file using perror().
9. Save one product record to a file.
10. Load multiple product records and display them.

Keep your source files, build commands, and short notes about any errors you resolved.

## 11. Capstone project deliverable

**Persistent Inventory Management System**

Requirements:

- Save product records to a file.
- Load records when the application starts.
- Preserve existing records when adding products.
- Handle a missing file appropriately.
- Detect malformed records and read errors.
- Prevent loading more records than the available capacity.
- Close files correctly and check relevant write/close failures.
- Keep storage operations separate from product-management logic.

We begin with text records. Binary serialization is covered on Day 25.

## 12. Assessment checklist

- [ ] Explain persistence and why it matters.
- [ ] Explain the role of FILE *.
- [ ] Open and close files safely.
- [ ] Distinguish reading, writing, and appending modes.
- [ ] Write formatted data with fprintf().
- [ ] Read formatted data with fscanf().
- [ ] Read lines with fgets().
- [ ] Handle file-opening and stream errors.
- [ ] Save and reload inventory records.
- [ ] Explain how the storage module interacts with the product module.

**Publishing this lesson does not mark the practical work or assessment complete.**

## 13. GitHub structure

    day-20/
    ├── README.md
    ├── examples/
    │   ├── file_open_close.c
    │   ├── file_write.c
    │   ├── file_read.c
    │   ├── file_append.c
    │   ├── file_line_operations.c
    │   ├── file_error_handling.c
    │   └── persistent_inventory/
    │       ├── main.c
    │       ├── product.h
    │       ├── product.c
    │       ├── storage.h
    │       └── storage.c
    ├── exercises/
    │   └── README.md
    └── project/
        └── README.md

---

## Lesson navigation

[← Day 19](../day-19/README.md) · [Day 21 →](../day-21/README.md)
