#ifndef PRODUCT_H
#define PRODUCT_H

#define PRODUCT_NAME_CAPACITY 50

struct Product {
    int id;
    int quantity;
    char name[PRODUCT_NAME_CAPACITY];
};

int is_valid_product(const struct Product *product);
void display_product(const struct Product *product);

#endif
