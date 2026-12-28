# Day 18 — Hash Tables and Efficient Lookup

**Phase:** III — Memory and Data Structures | **Standard:** C17 | **Time:** 3–4 hours

## Learning objectives
By the end of this lesson, you should be able to explain keys, hash functions, buckets, and collisions; calculate bucket indexes; implement separate chaining; insert, search, and delete records; explain load factor; and compare average-case with worst-case complexity.

## 1. Why hash tables?
Searching a linked list may require inspecting all N nodes: O(N). A hash table uses a key, such as a product ID, to calculate a bucket in which the record should be stored. With a suitable hash function and controlled load factor, lookup is average-case O(1). This is not a worst-case guarantee.

## 2. Key, hash function, bucket
- **Key:** value used to identify a record (our positive product ID).
- **Hash function:** transforms a key into an integer.
- **Bucket:** a position in the table where records mapped to that index are stored.

A simple teaching hash function is:

~~~c
size_t hash_function(int key, size_t capacity)
{
    /* Preconditions: key >= 0 and capacity > 0. */
    return (size_t)key % capacity;
}
~~~

With capacity 10, IDs 104 and 114 both map to bucket 4; ID 125 maps to bucket 5.

## 3. Collisions
A collision occurs when different keys map to the same bucket. Collisions are normal. The implementation must resolve them rather than discard one of the records.

## 4. Separate chaining
This lesson uses **separate chaining**. Each bucket points to a linked list. Multiple records mapped to one bucket are stored as nodes in that chain. This reuses Day 17 linked-list concepts.

~~~c
#define TABLE_SIZE 10
struct Product {
    int id;
    char name[50];
    int quantity;
    struct Product *next;
};
struct Product *table[TABLE_SIZE] = {NULL};
~~~

## 5. Core operations
**Insertion:** validate fields, calculate the bucket, traverse the chain to reject a duplicate ID, allocate a node, copy its name safely, and link it into the bucket.

**Search:** calculate the bucket and traverse only that chain until the key is found or the chain ends.

**Deletion:** update the pointer that refers to the target node, then free the removed node. A pointer-to-pointer supports deleting the head or any later node using the same logic.

The complete example returns 1 for successful insertion, 0 for invalid/duplicate data, and -1 for allocation failure.

## 6. Load factor
The load factor is records divided by buckets:

\[\alpha = \frac{\text{stored records}}{\text{bucket count}}\]

Seven records in ten buckets gives a load factor of 0.7. As the load factor increases, chains tend to become longer. A production implementation may resize the bucket array and redistribute records (rehashing). Today's required implementation keeps a fixed capacity so we can focus on core operations.

## 7. Complexity

| Operation | Average | Worst |
|---|---:|---:|
| Insert | O(1) | O(N) |
| Search | O(1) | O(N) |
| Delete | O(1) | O(N) |

Average performance depends on a suitable hash function and load factor. If most keys collide into one bucket, a chain may contain nearly every record.

## 8. Guided implementation
Compile the complete inventory example:

~~~bash
gcc -std=c17 -Wall -Wextra -Wpedantic examples/hash_inventory.c -o hash_inventory
./hash_inventory
~~~

The program inserts IDs 104, 114, and 125. IDs 104 and 114 intentionally collide in bucket 4. It searches for 114, deletes it, displays the remaining records, and frees every allocated node. Notice that deleting 114 does not delete 104.

## 9. Supporting examples
Study in order: hash_function.c, hash_collisions.c, separate_chaining.c, hash_insertion.c, hash_search.c, hash_deletion.c, load_factor.c, and hash_inventory.c.

## 10. Common mistakes
- Assuming distinct keys always produce distinct buckets.
- Ignoring collisions or checking only part of a chain for duplicates.
- Using zero capacity.
- Passing negative IDs without defining a policy.
- Failing to check allocation or release nodes.
- Treating average-case O(1) as a worst-case guarantee.

## 11. Independent exercises and project
Complete exercises/README.md and build the Hash-Based Inventory Registry described in project/README.md. Keep capacity fixed for the required version; resizing is optional only after the basic implementation works.

## 12. Assessment checklist
- [ ] Explain key, hash function, bucket, and collision.
- [ ] Calculate bucket indexes.
- [ ] Explain separate chaining.
- [ ] Insert without duplicate IDs.
- [ ] Search the correct chain.
- [ ] Delete head and non-head nodes safely.
- [ ] Explain load factor and complexity.
- [ ] Free every allocated node.

## Phase III milestone — Day 18
Days 13–18 cover pointer arithmetic, dynamic allocation, memory ownership and safety, recursion, linked structures, and hash-based lookup. Publishing this lesson does not complete the milestone: implementation, exercises, and assessment remain necessary.

**Next:** Day 19 — Header Files, Source Files, and the Preprocessor.

---

## Lesson navigation

[← Day 17](../day-17/README.md) · [Day 19 →](../day-19/README.md)
