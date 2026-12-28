# Day 16 — Recursion

**Phase III — Memory and Data Structures**  
**Language:** C17  
**Estimated learning time:** 3–4 hours  
**Practical project:** Recursive Inventory Analyzer

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain what recursion is.
2. Understand how a function calls itself.
3. Identify base cases and recursive cases.
4. Trace recursive function execution.
5. Understand how recursive calls use function call frames.
6. Implement recursive mathematical operations.
7. Traverse arrays recursively.
8. Compare recursion with iteration.
9. Recognize infinite recursion and stack overflow.
10. Apply recursion to inventory-management problems.

## 2. What is recursion?

Recursion is a programming technique in which a function calls itself to solve a problem.

Imagine counting backwards from 5 to 1:

```c
#include <stdio.h>

void countdown(int number)
{
    if (number == 0)
    {
        return;
    }

    printf("%d\\n", number);
    countdown(number - 1);
}

int main(void)
{
    countdown(5);
    return 0;
}
```

Output:

```text
5
4
3
2
1
```

The instruction `countdown(number - 1)` calls the same function with a smaller value. That is recursion.

## 3. The two essential components

Every properly designed recursive function needs two components.

### 3.1 Base case

The base case is the condition that stops recursion.

```c
if (number == 0)
{
    return;
}
```

When `number` reaches zero, the function stops calling itself. Without a reachable base case, recursion may continue until the program exhausts its available call stack.

### 3.2 Recursive case

The recursive case is the part where the function calls itself:

```c
countdown(number - 1);
```

Each call receives a smaller value. The problem progresses toward the stopping condition.

Ask two questions when designing a recursive function:

- When should recursion stop?
- How does each call make progress toward that stopping condition?

## 4. How recursion executes

Calling `countdown(5)` creates a sequence of calls:

```text
countdown(5)
  countdown(4)
    countdown(3)
      countdown(2)
        countdown(1)
          countdown(0)  <- base case
```

After the base case returns, the earlier calls return in reverse order. This is called *unwinding*.

Each recursive call has its own execution state. A call does not erase the previous call when it invokes the same function again.

## 5. Understanding the call stack

When a function is called, the program maintains information about that call, such as its local variables and where execution should continue after the function returns. This information is commonly managed using a call stack.

For example, when `process(3)` recursively calls `process(number - 1)`, the calls accumulate:

```text
process(3)  waiting
  process(2)  waiting
    process(1)  waiting
      process(0)  base case
```

When `process(0)` returns, the earlier calls resume and return too.

**Why this matters:** excessively deep recursion can exhaust the call stack and cause a stack overflow. C does not guarantee that recursive calls will be optimized away. Always consider recursion depth.

## 6. Mathematical recursion

### 6.1 Factorial

The factorial of a nonnegative integer is the product of all positive integers up to that number.

[
5! = 5 	imes 4 	imes 3 	imes 2 	imes 1 = 120
]

Recursive definition:

[
n! = n 	imes (n-1)!, qquad 0! = 1
]

C implementation:

```c
#include <stdio.h>

unsigned long long factorial(unsigned int number)
{
    if (number == 0)
    {
        return 1;
    }

    return number * factorial(number - 1);
}

int main(void)
{
    printf("Factorial: %llu\\n", factorial(5));
    return 0;
}
```

For an `unsigned long long` return type, inputs from 0 through 20 produce representable factorial results. Larger inputs overflow the type.

### 6.2 Sum of natural numbers

[
S(n) = n + S(n-1), qquad S(0) = 0
]

```c
#include <stdio.h>

int sum_numbers(int number)
{
    if (number == 0)
    {
        return 0;
    }

    return number + sum_numbers(number - 1);
}

int main(void)
{
    printf("Sum: %d\\n", sum_numbers(5));
    return 0;
}
```

Output: `Sum: 15`.

This introductory function assumes a nonnegative input and a result that fits in `int`.

## 7. Recursion with arrays

Recursion can process arrays one element at a time. We do not physically remove elements; instead, we change an index or count to represent the remaining part of the problem.

```c
#include <stdio.h>
#include <stddef.h>

int sum_array(const int values[], size_t count)
{
    if (count == 0)
    {
        return 0;
    }

    return values[count - 1] + sum_array(values, count - 1);
}

int main(void)
{
    int quantities[] = {10, 20, 30, 40, 50};
    size_t count = sizeof quantities / sizeof quantities[0];

    printf("Total: %d\\n", sum_array(quantities, count));
    return 0;
}
```

Output: `Total: 150`.

The count decreases with each call. The base case is reached when no elements remain.

## 8. Recursion versus iteration

Both recursion and iteration can solve repetitive problems.

**Using a loop:**

```c
int sum_iterative(int number)
{
    int total = 0;

    for (int i = 1; i <= number; i++)
    {
        total += i;
    }

    return total;
}
```

**Using recursion:**

```c
int sum_recursive(int number)
{
    if (number == 0)
    {
        return 0;
    }

    return number + sum_recursive(number - 1);
}
```

| Characteristic | Recursion | Iteration |
|---|---|---|
| Mechanism | Function calls itself | Loop repeats |
| Termination | Base case | Loop condition |
| Memory | Uses call frames | Usually less additional memory |
| Performance | Function-call overhead may apply | Often lower overhead |
| Best suited | Naturally recursive problems | Repetitive operations |

Neither technique is automatically better. The problem determines which approach makes more sense.

## 9. Common recursion mistakes

### Missing base case

```c
void repeat(int number)
{
    printf("%d\\n", number);
    repeat(number - 1);
}
```

This function never stops.

### Base case is unreachable

```c
void repeat(int number)
{
    if (number == 0)
    {
        return;
    }

    repeat(number + 1);
}
```

Starting with a positive number moves further away from zero.

### Not reducing the problem

```c
int calculate(int number)
{
    if (number == 0)
    {
        return 0;
    }

    return calculate(number);
}
```

The recursive call receives the same value. It never progresses.

### Excessive recursion depth

Even when the base case is correct, a sufficiently large input may exhaust the call stack. Consider maximum input and available resources.

## 10. Guided practical lab — Recursive Inventory Analyzer

We will create a program that:

1. Stores product information in an array.
2. Calculates total inventory quantity recursively.
3. Finds a product recursively.
4. Counts products recursively.
5. Displays product records recursively.

### Product structure

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
};
```

### Complete implementation

Create `recursive_inventory.c`.

```c
#include <stdio.h>
#include <stddef.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
};

long long calculate_total(
    const struct Product products[],
    size_t count,
    size_t index
)
{
    if (index == count)
    {
        return 0;
    }

    return products[index].quantity
           + calculate_total(products, count, index + 1);
}

int find_product(
    const struct Product products[],
    size_t count,
    size_t index,
    int target_id
)
{
    if (index == count)
    {
        return -1;
    }

    if (products[index].id == target_id)
    {
        return (int)index;
    }

    return find_product(products, count, index + 1, target_id);
}

size_t count_available(
    const struct Product products[],
    size_t count,
    size_t index
)
{
    if (index == count)
    {
        return 0;
    }

    size_t available = products[index].quantity > 0 ? 1 : 0;

    return available
           + count_available(products, count, index + 1);
}

void display_products(
    const struct Product products[],
    size_t count,
    size_t index
)
{
    if (index == count)
    {
        return;
    }

    printf("ID: %d | Name: %s | Quantity: %d\\n",
           products[index].id,
           products[index].name,
           products[index].quantity);

    display_products(products, count, index + 1);
}

int main(void)
{
    struct Product products[] =
    {
        {101, "Laptop", 20},
        {102, "Mouse", 0},
        {103, "Keyboard", 15},
        {104, "Monitor", 10}
    };

    size_t count = sizeof products / sizeof products[0];

    printf("INVENTORY RECORDS\\n");
    display_products(products, count, 0);

    printf("\\nTotal inventory quantity: %lld\\n",
           calculate_total(products, count, 0));

    printf("Available product types: %zu\\n",
           count_available(products, count, 0));

    int target_id = 103;
    int position = find_product(products, count, 0, target_id);

    if (position != -1)
    {
        printf("Product found: %s\\n", products[position].name);
    }
    else
    {
        printf("Product not found.\\n");
    }

    return 0;
}
```

Expected output:

```text
INVENTORY RECORDS
ID: 101 | Name: Laptop | Quantity: 20
ID: 102 | Name: Mouse | Quantity: 0
ID: 103 | Name: Keyboard | Quantity: 15
ID: 104 | Name: Monitor | Quantity: 10

Total inventory quantity: 45
Available product types: 3
Product found: Keyboard
```

### Engineering observation

All four functions use the same fundamental structure:

- A base case.
- A current operation.
- A recursive call with a changed index.

This is a reusable pattern for recursive array processing.

For a small demonstration, recursion is appropriate. For an inventory containing thousands or millions of records, iterative traversal may be preferable because it avoids building a deep call stack.

## 11. Independent exercises

### Level A — Understanding recursion

1. Explain recursion in your own words.
2. What is a base case?
3. What is a recursive case?
4. Explain why a recursive function needs a stopping condition.
5. Trace `countdown(4)` and list every function call.

### Level B — Mathematical recursion

6. Write a recursive function that calculates the sum of integers from 1 to N.
7. Write a recursive factorial function.
8. Write a recursive function that calculates the power of a number.
9. Write a recursive function that calculates the Nth Fibonacci number.

### Level C — Array recursion

10. Write a recursive function that finds the largest value in an array.
11. Write a recursive function that calculates the average of an array.
12. Write a recursive function that searches for a specified integer.
13. Write a recursive function that counts the number of positive elements in an array.

### Engineering challenge

Extend the Recursive Inventory Analyzer:

- Add a function that finds the product with the highest quantity.
- Add a function that calculates the total value of inventory.
- Add a function that counts products with zero stock.
- Add a function that displays products in reverse order.

For each function, identify its base case and explain how the problem becomes smaller.

## 12. Assessment checklist

| Competency | Expected result |
|---|---|
| Recursion | Explain a function calling itself |
| Base case | Identify the stopping condition |
| Recursive case | Identify how the problem reduces |
| Call stack | Explain recursive execution |
| Unwinding | Explain how calls return |
| Mathematical recursion | Implement factorial and summation |
| Array recursion | Traverse and process arrays |
| Safety | Identify infinite recursion and stack overflow |
| Engineering application | Build recursive inventory operations |

## 13. Connection to the next lessons

- **Day 17:** Linked lists, stacks, and queues.
- **Day 18:** Hash tables and efficient lookup.

Linked lists are especially interesting because their nodes connect through pointers, and they can also be processed recursively.

## Completion rule

Publishing this lesson does not mean Day 16 is complete. Completion requires the learner to implement the practical application, attempt the independent exercises, and demonstrate the expected competencies.

---

## Lesson navigation

[← Day 15](../day-15/README.md) · [Day 17 →](../day-17/README.md)
