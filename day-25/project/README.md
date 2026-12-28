# Day 25 Project — Binary Inventory Store

## Objective

Build a small binary storage module for inventory records. Define the file format rather than relying on the compiler's in-memory structure layout.

## Record format

Use the following logical fields:

| Field | Representation |
|---|---|
| Product ID | 4-byte unsigned integer, little-endian |
| Quantity | 4-byte unsigned integer, little-endian |
| Price | 8-byte signed integer, cents, little-endian |
| Name | 50 bytes, null-terminated, zero-padded |

The record is therefore 66 bytes. Encode and decode each integer explicitly. Do not write a C structure directly to the file.

For the first version, define a file header containing:

- A four-byte magic signature, such as `INV1`.
- A format version byte.
- A record count encoded as a 32-bit little-endian unsigned integer.

Document the exact header byte layout in your design note. Reject files with an unexpected signature or unsupported version.

## Required operations

Implement functions to:

- Save a sequence of product records.
- Load records from a binary file.
- Validate decoded records.
- Report malformed or incomplete files.
- Release any allocated memory on all failure paths.

You may choose the API signatures. Keep the storage implementation separate from `main.c`.

## Validation requirements

- Product ID must be positive.
- Quantity must be within the chosen application range.
- Price must not be negative.
- Name must be non-empty and fit in the fixed field.
- A name field must contain a null terminator.
- Reject incomplete headers and records.
- Check file I/O and close errors.
- Check record-count and allocation-size calculations for overflow before allocating.

## Suggested structure

```text
day-25/project/
├── README.md
├── binary_store.h
├── binary_store.c
├── main.c
└── FORMAT.md
```

## Test cases

1. Save and load several valid products.
2. Load a file with only part of the header.
3. Load a file with a valid header but an incomplete record.
4. Load a file with the wrong magic signature.
5. Load an unsupported format version.
6. Test an invalid or unterminated name field.
7. Test zero records.
8. Test a missing file.
9. Confirm that loaded values match the saved values.

## Deliverables

- Public storage interface.
- Binary encoding and decoding implementation.
- Demonstration program.
- `FORMAT.md` documenting the byte layout and version.
- Test results and a short explanation of why the format is more portable than raw structure serialization.

## Review questions

- Why is a fixed-width integer useful in a file format?
- Why must byte order be specified?
- Why is a structure's raw memory image not a portable specification?
- How does the magic signature help identify a file?
- Why should the format include a version?
