#ifndef PRODUCT_H
#define PRODUCT_H

typedef struct Product {
    int id;
    char name[50];
    int quantity;
    double price;
} Product;

int product_set_quantity(Product *product, int quantity);
double product_value(const Product *product);

#endif
