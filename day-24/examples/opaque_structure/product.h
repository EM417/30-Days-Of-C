#ifndef OPAQUE_PRODUCT_H
#define OPAQUE_PRODUCT_H

struct Product;

struct Product *product_create(int id, const char *name,
                               int quantity, double price);
void product_destroy(struct Product *product);
int product_set_quantity(struct Product *product, int quantity);
int product_get_quantity(const struct Product *product, int *quantity);
double product_value(const struct Product *product);

#endif
