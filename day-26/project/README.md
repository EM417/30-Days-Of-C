# Day 26 Project — Inventory Performance Analyzer

## Objective

Build a C program that analyses inventory searching and sorting performance. The project connects the algorithms and data structures introduced in Days 12, 17, and 18.

## Required operations

1. Generate or load an inventory dataset.
2. Search for products using linear search.
3. Sort products by ID.
4. Search the sorted inventory using binary search.
5. Count comparisons performed by each search.
6. Measure execution time.
7. Report and explain the results.

## Dataset sizes

| Dataset | Number of products |
|---|---:|
| Small | 100 |
| Medium | 10,000 |
| Large | 100,000 |
| Extra large | 1,000,000 |

## Experimental design

Use the same dataset and search targets for both search algorithms. Test targets at the beginning, middle, end, and absent from the dataset.

Binary search requires sorted data. Sort once before the binary-search trials and report sorting/preparation time separately from lookup time. Do not silently include the sorting cost in only one algorithm's search measurement.

Record:

- Dataset size.
- Target and its position or absence.
- Comparison count.
- Elapsed time.
- Compiler and optimisation settings.
- Number of repeated trials and summary statistic.

Use identical build settings and input data for comparable measurements. Repeat trials. Explain that measured time is affected by the machine, compiler, optimisation, operating-system activity, and timer resolution.

## Suggested structure

```text
inventory_performance_analyzer/
├── README.md
├── main.c
├── inventory.h
├── inventory.c
├── search.h
├── search.c
├── benchmark.h
└── benchmark.c
```

You may adjust the module structure when justified by the design.

## Validation

- Confirm both search methods return the same result.
- Test an empty dataset.
- Test a one-record dataset.
- Test a missing ID.
- Test the first, middle, and last IDs.
- Check allocation-size calculations before allocating large datasets.
- Ensure generated IDs are unique and sorted before binary search.
- Avoid integer overflow in comparison counters and size calculations.

## Deliverables

- Working Inventory Performance Analyzer.
- Source code separated into sensible modules.
- Benchmark results for at least three dataset sizes.
- A short report comparing theoretical complexity with measured behaviour.
- An explanation of the trade-offs between arrays, linked lists, and hash tables.

## Review questions

1. Why does binary search require sorted data?
2. Why is sorting preparation cost relevant?
3. Why can measured time differ between runs?
4. Why can hash-table lookup degrade to linear time?
5. Which data structure would you select for frequent ID lookups, and what trade-offs would you consider?
