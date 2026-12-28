#ifndef PRODUCT_H
#define PRODUCT_H

struct Product {
    int id;
    char name[50];
    int quantity;
};

void display_product(const struct Product *product);
int update_quantity(struct Product *product, int quantity);

#endif
