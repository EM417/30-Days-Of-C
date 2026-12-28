#include <stdio.h>

enum ValueType
{
    INTEGER_VALUE,
    DECIMAL_VALUE
};

union NumericValue
{
    int integer;
    double decimal;
};

struct TaggedValue
{
    enum ValueType type;
    union NumericValue value;
};

void display_value(const struct TaggedValue *item)
{
    switch (item->type)
    {
        case INTEGER_VALUE:
            printf("Integer: %d\n", item->value.integer);
            break;

        case DECIMAL_VALUE:
            printf("Decimal: %.2f\n", item->value.decimal);
            break;

        default:
            printf("Unknown value type.\n");
            break;
    }
}

int main(void)
{
    struct TaggedValue first = {
        .type = INTEGER_VALUE,
        .value.integer = 42
    };

    struct TaggedValue second = {
        .type = DECIMAL_VALUE,
        .value.decimal = 3.14159
    };

    display_value(&first);
    display_value(&second);

    printf("Size of union: %zu bytes\n", sizeof(union NumericValue));

    return 0;
}
