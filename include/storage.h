#ifndef STORAGE_H
#define STORAGE_H

#include "models.h"

/* Initialize state memory and load all data files */
int storageInit(InventoryState *state);
void storageFree(InventoryState *state);

/* Load / save individual binary files */
int storageLoadProducts(InventoryState *state);
int storageSaveProducts(const InventoryState *state);

int storageLoadSuppliers(InventoryState *state);
int storageSaveSuppliers(const InventoryState *state);

/* Transactions are append-only */
int storageGetNextTransId(void);
int storageAppendTransaction(const Transaction *trans);
int storageLoadTransactions(Transaction *outList, int maxCount, int *outCount);

/* Save all mutable tables */
int storageSaveAll(const InventoryState *state);

#endif /* STORAGE_H */
