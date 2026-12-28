#include <stdio.h>
#include <stddef.h>

static size_t hash_function(int key, size_t capacity)
{
    return (size_t)key % capacity;
}

int main(void)
{
    const size_t capacity = 10;
    const int first = 104;
    const int second = 114;
    size_t first_bucket = hash_function(first, capacity);
    size_t second_bucket = hash_function(second, capacity);

    printf("%d -> bucket %zu\n", first, first_bucket);
    printf("%d -> bucket %zu\n", second, second_bucket);
    if (first_bucket == second_bucket) {
        puts("Collision: both keys map to the same bucket.");
    }
    return 0;
}
