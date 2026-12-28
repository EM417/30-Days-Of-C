#include <stdio.h>

enum ProductCategory
{
    ELECTRONICS = 1,
    CLOTHING,
    FURNITURE,
    FOOD
};

const char *category_name(enum ProductCategory category)
{
    switch (category)
    {
        case ELECTRONICS: return "Electronics";
        case CLOTHING: return "Clothing";
        case FURNITURE: return "Furniture";
        case FOOD: return "Food";
        default: return "Unknown";
    }
}

int main(void)
{
    for (int value = ELECTRONICS; value <= FOOD; value++)
    {
        printf("%d: %s\n",
               value,
               category_name((enum ProductCategory)value));
    }

    return 0;
}
