#include <stdio.h>
#include <stddef.h>

static size_t hash_function(int key, size_t capacity)
{
    /* Preconditions: key >= 0 and capacity > 0. */
    return (size_t)key % capacity;
}

int main(void)
{
    const int key = 104;
    const size_t capacity = 10;
    printf("Key %d maps to bucket %zu\n",
           key, hash_function(key, capacity));
    return 0;
}
