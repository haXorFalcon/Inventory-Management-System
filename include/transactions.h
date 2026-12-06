#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include "models.h"

/* Core stock operations: return 0 on success, negative error code on failure */
int transactionStockIn(InventoryState *state, int productId, int qty,
                       int supplierId, Transaction *outTrans);
int transactionStockOut(InventoryState *state, int productId, int qty,
                        Transaction *outTrans);

/* Interactive UI flows */
void transactionsStockInFlow(InventoryState *state);
void transactionsStockOutFlow(InventoryState *state);
void transactionsViewHistory(void);

#endif /* TRANSACTIONS_H */
