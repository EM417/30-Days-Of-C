# Day 25 Exercises — Binary Files and Serialization

Complete the exercises by writing, compiling, and testing C programs.

## A. Binary file fundamentals

1. Write an integer to a binary file and read it back.
2. Store five floating-point values and read them back.
3. Save one student record using a structure and explain the limitations of this approach.
4. Save an array of ten records and read the records back.
5. Write a program that reports how many complete records were read.
6. Create a deliberately incomplete file and detect that it does not contain a full record.

## B. File positioning

7. Use `fseek` to access the third fixed-size record.
8. Use `ftell` to inspect the current file position.
9. Explain what `SEEK_SET`, `SEEK_CUR`, and `SEEK_END` mean.

## C. Serialization design

10. Explain why saving a pointer value does not save the object it points to.
11. Explain how structure padding can affect raw structure files.
12. Implement explicit little-endian encoding and decoding for a 32-bit unsigned integer.

## Completion criteria

- Check every file-open result.
- Check the number of complete items written and read.
- Check close errors after writing.
- Test empty and incomplete files.
- Explain the portability limitations of raw structure serialization.
- Demonstrate that your explicit integer encoder and decoder preserve the value.
