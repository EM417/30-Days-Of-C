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
