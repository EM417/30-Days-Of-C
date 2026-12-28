#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product
{
    int id;
    char *name;
    int quantity;
};

struct Product *create_product(int id, const char *name, int quantity)
{
    if (name == NULL || id <= 0 || quantity < 0)
    {
        return NULL;
    }

    struct Product *product = malloc(sizeof *product);

    if (product == NULL)
    {
        return NULL;
    }

    product->name = malloc(strlen(name) + 1);

    if (product->name == NULL)
    {
        free(product);
        return NULL;
    }

    strcpy(product->name, name);
    product->id = id;
    product->quantity = quantity;

    return product;
}

void display_product(const struct Product *product)
{
    if (product == NULL)
    {
        return;
    }

    printf("ID: %d\\n", product->id);
    printf("Name: %s\\n", product->name);
    printf("Quantity: %d\\n", product->quantity);
}

void destroy_product(struct Product *product)
{
    if (product == NULL)
    {
        return;
    }

    free(product->name);
    free(product);
}

struct Product *clone_product(const struct Product *source)
{
    if (source == NULL)
    {
        return NULL;
    }

    return create_product(source->id, source->name, source->quantity);
}

int main(void)
{
    struct Product *first = create_product(101, "Laptop", 20);

    if (first == NULL)
    {
        return 1;
    }

    struct Product *second = clone_product(first);

    if (second == NULL)
    {
        destroy_product(first);
        return 1;
    }

    display_product(first);
    printf("\\nCloned product:\\n");
    display_product(second);

    destroy_product(first);
    destroy_product(second);

    first = NULL;
    second = NULL;

    return 0;
}
