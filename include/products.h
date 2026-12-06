#ifndef PRODUCTS_H
#define PRODUCTS_H

#include "models.h"

/* Core operations (also testable directly) */
int productFindIndexById(const InventoryState *state, int id);
int productAdd(InventoryState *state, const Product *p);
int productUpdate(InventoryState *state, int id, const char *newName,
                  int newQty, float newPurchase, float newSelling, int newSupplierId);
int productDelete(InventoryState *state, int id);

/* Interactive UI flows */
void productsMenu(InventoryState *state);
void productsAddFlow(InventoryState *state);
void productsUpdateFlow(InventoryState *state);
void productsDeleteFlow(InventoryState *state);
void productsViewAll(const InventoryState *state);
void productsSearchFlow(const InventoryState *state);
void productsViewBySupplierFlow(const InventoryState *state);

#endif /* PRODUCTS_H */
