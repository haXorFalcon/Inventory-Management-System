#ifndef SUPPLIERS_H
#define SUPPLIERS_H

#include "models.h"

/* Core operations */
int supplierFindIndexById(const InventoryState *state, int id);
int supplierAdd(InventoryState *state, const Supplier *s);
int supplierUpdate(InventoryState *state, int id, const char *name,
                   const char *phone, const char *email, const char *address);
int supplierDelete(InventoryState *state, int id);

/* Interactive UI flows */
void suppliersMenu(InventoryState *state);
void suppliersAddFlow(InventoryState *state);
void suppliersUpdateFlow(InventoryState *state);
void suppliersDeleteFlow(InventoryState *state);
void suppliersViewAll(const InventoryState *state);

#endif /* SUPPLIERS_H */
