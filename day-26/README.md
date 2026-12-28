# Day 26 — Algorithmic Complexity and Performance

**Phase:** V — Applied C Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Capstone:** Inventory Management System

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain algorithmic complexity.
2. Distinguish time complexity from space complexity.
3. Identify constant, linear, quadratic, and logarithmic growth.
4. Understand Big-O notation.
5. Analyse loops and nested loops.
6. Compare searching and sorting algorithms.
7. Explain best-case, average-case, and worst-case performance.
8. Measure execution time in C.
9. Identify inefficient operations and improve them.
10. Explain the relationship between data structures and performance.

## 1. What is algorithmic complexity?

An algorithm is a sequence of instructions used to solve a problem.

Suppose an inventory contains 10 products and you want to find product ID 105. One approach is to inspect every product until you find it. Another is to organise the products so that each comparison can eliminate half of the remaining search range.

Both approaches can return the same answer, but they do not necessarily require the same amount of work.

**Algorithmic complexity** describes how the resources required by an algorithm change as its input size increases.

Two major resources are:

- **Time complexity:** How the amount of computational work grows.
- **Space complexity:** How the amount of additional memory required grows.

## 2. Understanding Big-O notation

We represent input size using (n). Big-O notation describes an algorithm's growth rate as (n) becomes larger. It is not a direct measurement of seconds.

For example, an inventory might contain 100 products, so (n = 100). We want to understand what happens when the inventory grows to 1,000, 10,000, or 1,000,000 products.

### Common complexity classes

**O(1) — Constant time**

The number of operations does not grow with the input size.

```c
int first = products[0];
```

**O(n) — Linear time**

The work grows proportionally with the number of elements.

```c
for (int i = 0; i < n; i++) {
    printf("%d\\n", products[i]);
}
```

**O(n²) — Quadratic time**

Nested loops can cause work to grow quadratically.

```c
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        printf("%d %d\\n", i, j);
    }
}
```

**O(log n) — Logarithmic time**

Each step reduces the remaining search space, typically by half. Binary search is a common example.

```c
while (low <= high) {
    int mid = low + (high - low) / 2;
    /* Eliminate half the search range. */
}
```

The following table shows simplified operation counts for representative algorithms:

| n | O(1) | O(log₂ n), rounded up | O(n) | O(n²) |
|---:|---:|---:|---:|---:|
| 10 | 1 | 4 | 10 | 100 |
| 100 | 1 | 7 | 100 | 10,000 |
| 1,000 | 1 | 10 | 1,000 | 1,000,000 |
| 10,000 | 1 | 14 | 10,000 | 100,000,000 |

These are mathematical growth illustrations, not exact CPU instruction counts.

## 3. Analysing loops

Consider:

```c
for (int i = 0; i < n; i++) {
    process(i);
}
```

The loop executes (n) times, so its complexity is (O(n)).

Now consider:

```c
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        process_pair(i, j);
    }
}
```

The outer loop executes (n) times, and the inner loop executes (n) times for each outer iteration:

[
T(n) = n 	imes n = O(n^2)
]

Useful rules:

- A single loop over (n) elements is generally (O(n)).
- Two independent sequential loops are generally (O(n)), not (O(n^2)).
- Two nested loops over (n) elements are generally (O(n^2)).
- Repeatedly halving the remaining input is generally (O(log n)).
- Ignore constant multipliers and lower-order terms in standard Big-O growth classification.

For example:

[
T(n) = 3n^2 + 5n + 10 = O(n^2)
]

## 4. Best-case, average-case, and worst-case complexity

Consider linear search:

```c
int find_product(const int ids[], int count, int target)
{
    for (int i = 0; i < count; i++) {
        if (ids[i] == target) {
            return i;
        }
    }

    return -1;
}
```

If the target is at index zero, only one comparison is needed. If it is at the final index, almost every element is examined. If it is absent, every element is examined.

| Case | Comparisons | Complexity |
|---|---:|---|
| Best | 1 | O(1) |
| Average | Proportional to n | O(n) |
| Worst | n | O(n) |

The worst case is important when establishing performance guarantees.

## 5. Comparing searching algorithms

We previously implemented linear search, binary search, and hash-table lookup. Their complexity helps explain the trade-offs.

| Algorithm | Average | Worst | Requirement |
|---|---:|---:|---|
| Linear search | O(n) | O(n) | None |
| Binary search | O(log n) | O(log n) | Sorted data |
| Hash-table lookup | O(1) | O(n) | Suitable hash table and distribution |

Binary search is not automatically better than linear search: the data must be sorted, and maintaining sorted order has a cost. Hash tables offer excellent average lookup performance, but collisions and poor hash distribution can degrade performance.

## 6. Comparing sorting algorithms

| Algorithm | Best case | Average | Worst |
|---|---:|---:|---:|
| Bubble sort with early-exit optimisation | O(n) | O(n²) | O(n²) |
| Selection sort | O(n²) | O(n²) | O(n²) |
| Merge sort | O(n log n) | O(n log n) | O(n log n) |

Bubble sort and selection sort are useful for understanding sorting fundamentals, but they are generally unsuitable for large datasets. Merge sort divides a problem into smaller parts and combines the results. It is an extension topic for this day.

## 7. Space complexity

Consider calculating a total:

```c
int total = 0;

for (int i = 0; i < count; i++) {
    total += quantities[i];
}
```

The algorithm uses a fixed number of additional variables. Its auxiliary space complexity is (O(1)).

Now consider allocating another array proportional to the input:

```c
int *copy = malloc(count * sizeof *copy);
```

Assuming the allocation succeeds, the additional space complexity is (O(n)). Include `<stdlib.h>` when using `malloc`.

## 8. Measuring execution time in C

Big-O describes growth mathematically. Benchmarking helps us understand actual performance on a particular system.

C provides `clock()` through `time.h`.

```c
#include <stdio.h>
#include <time.h>

int main(void)
{
    clock_t start = clock();

    volatile long long total = 0;

    for (long long i = 0; i < 10000000; i++) {
        total += i;
    }

    clock_t end = clock();

    if (start == (clock_t)-1 || end == (clock_t)-1) {
        fprintf(stderr, "CPU time measurement is unavailable.\\n");
        return 1;
    }

    double elapsed =
        (double)(end - start) / CLOCKS_PER_SEC;

    printf("Total: %lld\\n", total);
    printf("CPU time: %.6f seconds\\n", elapsed);

    return 0;
}
```

Terminology:

- `clock_t`: Type used to represent processor clock measurements.
- `clock()`: Returns an approximation of processor time used by the program.
- `CLOCKS_PER_SEC`: Converts clock ticks into seconds.

Benchmarking requires care. Compiler optimisation, operating-system activity, input sizes, and repeated runs can affect results. Use the same input and build settings when comparing algorithms. Run multiple trials and avoid drawing conclusions from one measurement.

## 9. Practical engineering lab — Inventory Performance Analyzer

Build a program that analyses the performance of inventory operations.

The program should:

1. Generate or load an inventory dataset.
2. Search for products using linear search.
3. Sort products.
4. Search the sorted inventory using binary search.
5. Count comparisons performed by each search.
6. Measure execution time.
7. Report and explain the results.

Use controlled dataset sizes:

| Dataset | Number of products |
|---|---:|
| Small | 100 |
| Medium | 10,000 |
| Large | 100,000 |
| Extra large | 1,000,000 |

Compare the algorithms using the same dataset and search targets. For a fair search comparison, sort the data before binary search and account for sorting as a separate preparation cost. Test targets at the beginning, middle, end, and absent from the dataset.

## 10. Independent exercises

1. Explain algorithmic complexity in your own words.
2. Explain the difference between time and space complexity.
3. Determine the complexity of a loop that executes (n) times.
4. Determine the complexity of two nested loops.
5. Analyse two sequential loops.
6. Explain why binary search requires sorted data.
7. Compare linear search and binary search.
8. Explain best-case and worst-case complexity.
9. Determine the complexity of an algorithm that halves its input on each iteration.
10. Explain why hash-table lookup can degrade to (O(n)).
11. Determine the space complexity of an algorithm allocating an array of size (n).
12. Benchmark two searching algorithms and explain the results.

## 11. Capstone connection

Our Inventory Management System has evolved through several data structures:

- Arrays
- Linked lists
- Stacks and queues
- Hash tables

Each structure offers different trade-offs. A linked list provides convenient insertion and deletion at known positions, but searching for an arbitrary element is linear. A hash table provides fast average lookup, but requires additional memory and a strategy for handling collisions.

The engineering goal is to select a data structure based on the operations the application performs most frequently.

## Assessment checklist

- [ ] Explain Big-O notation.
- [ ] Analyse single and nested loops.
- [ ] Distinguish O(1), O(n), O(log n), and O(n²).
- [ ] Explain best, average, and worst cases.
- [ ] Analyse linear and binary search.
- [ ] Explain sorting complexity.
- [ ] Calculate auxiliary space complexity.
- [ ] Measure execution time in C.
- [ ] Compare algorithm performance using controlled experiments.
- [ ] Explain the trade-offs between data structures.

## Completion policy

Publishing this lesson does not mark Day 26 as practically complete. Practical implementation and assessment remain pending until the required work is demonstrated.

---

## Lesson navigation

[← Day 25](../day-25/README.md) · [Day 27 →](../day-27/README.md)
