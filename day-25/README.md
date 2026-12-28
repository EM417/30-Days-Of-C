# Day 25 — Binary Files and Serialization

**Phase:** V — Applied C Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Capstone:** Inventory Management System

## Learning objectives

By the end of this lesson, you should be able to:

1. Distinguish text files from binary files.
2. Use binary file modes with `fopen`.
3. Write and read data with `fwrite` and `fread`.
4. Explain serialization and deserialization.
5. Recognize the limitations of writing a C structure's raw memory image.
6. Explain structure padding and endianness.
7. Detect incomplete reads and writes.
8. Encode and decode a simple portable binary field.
9. Design a basic binary record format for inventory data.

## 1. Text files and binary files

Day 20 introduced text-file persistence. A text file might contain:

```text
101 12 Keyboard
102 8 Mouse
103 20 Monitor
```

These characters represent values. A binary file stores bytes according to a representation chosen by the application.

| Characteristic | Text file | Binary file |
|---|---|---|
| Human readability | Usually high | Usually low |
| Parsing | Convert text to values | Interpret bytes according to a format |
| Compactness | Often less compact | Can be more compact |
| Portability | Often easier | Depends on the format |
| Inspection | Text editor | Hex editor or diagnostic program |

Neither format is automatically better. Choose according to the application's requirements.

## 2. Binary file modes

Use `fopen` with a binary mode:

| Mode | Meaning |
|---|---|
| `"rb"` | Read binary |
| `"wb"` | Write binary; truncate existing file |
| `"ab"` | Append binary |
| `"rb+"` | Read and write an existing file |
| `"wb+"` | Read and write; truncate existing file |
| `"ab+"` | Read and append |

Example:

```c
FILE *file = fopen("inventory.dat", "wb");

if (file == NULL) {
    perror("fopen");
    return 1;
}
```

The `b` indicates binary mode. It matters on systems such as Windows, where text mode can translate certain byte sequences.

## 3. Writing bytes with fwrite

The function has this form:

```c
fwrite(pointer, size, count, file);
```

- `pointer`: address of the data to write.
- `size`: size in bytes of one item.
- `count`: number of items requested.
- `file`: destination stream.

Example:

```c
int quantity = 25;
size_t written = fwrite(&quantity, sizeof quantity, 1, file);

if (written != 1) {
    fprintf(stderr, "Could not write complete quantity.\\n");
}
```

The return value is the number of complete items written, not the number of bytes.

See `examples/binary_write.c`.

## 4. Reading bytes with fread

The complementary function is:

```c
fread(pointer, size, count, file);
```

Example:

```c
int quantity = 0;
size_t received = fread(&quantity, sizeof quantity, 1, file);

if (received != 1) {
    if (ferror(file)) {
        perror("fread");
    } else {
        fprintf(stderr, "No complete value was available.\\n");
    }
}
```

A return value smaller than the requested count means the requested number of complete items was not read. It may indicate end-of-file or a read error. Use `feof` and `ferror` to distinguish the conditions.

See `examples/binary_read.c`.

## 5. Serialization and deserialization

**Serialization** converts structured information into a representation suitable for storage or transmission.

**Deserialization** reconstructs information from that representation.

Consider:

```c
typedef struct {
    int id;
    int quantity;
    double price;
    char name[50];
} Product;
```

A tempting approach is:

```c
fwrite(&product, sizeof product, 1, file);
```

This writes the structure's memory image. It is sometimes acceptable for a controlled, same-program, same-platform exercise, but it is not a general portable file format.

## 6. Why raw structure serialization is risky

A C structure may contain padding bytes inserted for alignment. Its layout can vary with compiler, target architecture, and ABI.

Other portability concerns include:

- The sizes and representations of integer types can vary.
- Multi-byte values can use different byte orders.
- Floating-point representation is not universally guaranteed to be identical.
- Pointer values refer to process memory and are not persistent object identities.
- A structure's layout can change when fields are added or reordered.

See `examples/raw_structure.c` for a deliberately simple demonstration. Treat it as a local experiment, not a portable storage design.

## 7. Fixed-width integer types and endianness

The header `stdint.h` provides exact-width types such as `uint32_t` when the implementation supports them. A `uint32_t` is exactly 32 bits, but writing it directly still uses the host's byte order.

**Endianness** describes the order of bytes in a multi-byte value.

For the value `0x12345678`:

- Big-endian byte order: `12 34 56 78`
- Little-endian byte order: `78 56 34 12`

A portable format must choose a byte order and encode/decode consistently.

See `examples/endian_demo.c`.

## 8. Explicit integer encoding

A portable approach is to define the file representation byte by byte. For example, encode a 32-bit unsigned integer in little-endian order:

```c
bytes[0] = (unsigned char)(value);
bytes[1] = (unsigned char)(value >> 8);
bytes[2] = (unsigned char)(value >> 16);
bytes[3] = (unsigned char)(value >> 24);
```

Decoding reverses this operation. This makes the byte order explicit rather than depending on the host's native representation.

See `examples/portable_integer.c`.

## 9. File positioning

C provides:

| Function | Purpose |
|---|---|
| `fseek` | Move the file position |
| `ftell` | Obtain the current file position |
| `rewind` | Move to the beginning |

Example:

```c
if (fseek(file, 0L, SEEK_SET) != 0) {
    perror("fseek");
}
```

For fixed-size records, positioning can be used to reach a record offset. Ensure the offset calculation is valid and representable. See `examples/file_positioning.c`.

## 10. Practical lab: binary inventory records

The project specification asks you to build a small binary inventory store. The record format should explicitly define:

- Product ID as a 32-bit unsigned integer.
- Quantity as a 32-bit unsigned integer.
- Price as a 64-bit signed integer representing cents.
- Name as a fixed sequence of 50 bytes.

For portability, encode each integer explicitly in a selected byte order. Do not write the in-memory structure directly and assume its layout is portable.

Your implementation should validate:

- File opening and closing.
- Complete reads and writes.
- Incomplete records and malformed data.
- Product-name termination and valid name length.
- Numeric ranges and domain constraints.
- File format identity and version.

A useful binary format begins with a small header containing a magic signature and version number. This lets the reader reject unrelated or unsupported files rather than interpreting arbitrary bytes as product records.

## 11. Common mistakes

- Opening a binary file with an inappropriate mode.
- Ignoring the return value of `fwrite` or `fread`.
- Treating a partial record as complete.
- Writing pointer values and expecting them to remain meaningful.
- Assuming raw structures are portable.
- Forgetting to check errors reported by `fclose` after writing.
- Failing to validate loaded data.
- Changing a format without a versioning strategy.

## 12. Independent exercises

1. Write an integer to a binary file and read it back.
2. Store five floating-point values and read them back.
3. Save one student record using a structure.
4. Save an array of ten records.
5. Read a file containing multiple records.
6. Detect a file ending in the middle of a record.
7. Use `fseek` to access the third fixed-size record.
8. Use `ftell` to inspect the file position.
9. Explain why saving a pointer value does not save the pointed-to object.
10. Explain why raw structure serialization may fail across systems.
11. Design a field-by-field product record format.
12. Implement explicit little-endian encoding and decoding for a 32-bit integer.

## 13. Capstone connection

The Inventory Management System is moving from basic text persistence toward a defined storage format. Binary persistence introduces compact records, byte-level validation, explicit representations, and format versioning.

The goal is not merely to save bytes. The goal is to define a format that the program can read safely and consistently.

## Assessment checklist

- [ ] Explain text versus binary files.
- [ ] Use `fread` and `fwrite`.
- [ ] Explain serialization and deserialization.
- [ ] Detect incomplete binary reads.
- [ ] Explain structure padding.
- [ ] Explain endianness.
- [ ] Explain why raw pointers should not be serialized.
- [ ] Build the binary inventory project.
- [ ] Demonstrate successful save and reload.
- [ ] Explain the limitations and version of the chosen format.

## Suggested workflow

1. Study the text/binary distinction and file modes.
2. Compile and run the write and read examples.
3. Inspect the raw structure example and identify its portability limitations.
4. Study byte order and explicit integer encoding.
5. Complete the independent exercises.
6. Implement and test the binary inventory project.

**Completion policy:** Publishing this lesson does not mark Day 25 as practically complete. Practical implementation and assessment remain pending until the required work is demonstrated.

---

## Lesson navigation

[← Day 24](../day-24/README.md) · [Day 26 →](../day-26/README.md)
