#ifndef REPORTS_H
#define REPORTS_H

#include "models.h"

/* Core calculations */
double reportsCalculateTotalStockValue(const InventoryState *state);
double reportsCalculateTotalRetailValue(const InventoryState *state);
int reportsCountLowStock(const InventoryState *state, int threshold);

/* Interactive UI flows */
void reportsMenu(const InventoryState *state);
void reportsStockValueFlow(const InventoryState *state);
void reportsLowStockFlow(const InventoryState *state);
void reportsRecentTransactionsFlow(void);

#endif /* REPORTS_H */
