#ifndef STORAGE_H
#define STORAGE_H

#include "product.h"

int save_products(const char *filename,
                  const struct Product products[],
                  int count);

/*
 * Returns the number of records loaded on success.
 * Returns -1 on open, format, capacity, or read failure.
 * The caller must discard the output array if loading fails.
 */
int load_products(const char *filename,
                  struct Product products[],
                  int capacity);

#endif
