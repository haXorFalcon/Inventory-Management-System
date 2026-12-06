#include "reports.h"
#include "storage.h"
#include "transactions.h"
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>

double reportsCalculateTotalStockValue(const InventoryState *state)
{
    if (state == NULL || state->products == NULL) return 0.0;
    double total = 0.0;
    for (int i = 0; i < state->productCount; i++) {
        total += (double)state->products[i].quantity * (double)state->products[i].purchasePrice;
    }
    return total;
}

double reportsCalculateTotalRetailValue(const InventoryState *state)
{
    if (state == NULL || state->products == NULL) return 0.0;
    double total = 0.0;
    for (int i = 0; i < state->productCount; i++) {
        total += (double)state->products[i].quantity * (double)state->products[i].sellingPrice;
    }
    return total;
}

int reportsCountLowStock(const InventoryState *state, int threshold)
{
    if (state == NULL || state->products == NULL) return 0;
    int count = 0;
    for (int i = 0; i < state->productCount; i++) {
        if (state->products[i].quantity <= threshold) {
            count++;
        }
    }
    return count;
}

void reportsStockValueFlow(const InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("TOTAL STOCK VALUE REPORT");

    if (state->productCount == 0) {
        uiInfo("No records found.");
        uiPause();
        return;
    }

    long long totalUnits = 0;
    for (int i = 0; i < state->productCount; i++) {
        totalUnits += state->products[i].quantity;
    }

    double costValue = reportsCalculateTotalStockValue(state);
    double retailValue = reportsCalculateTotalRetailValue(state);

    printf("  Distinct Products        : %d\n", state->productCount);
    printf("  Total Units in Stock     : %lld\n", totalUnits);
    printf("  Total Stock Value (Cost) : %.2f\n", costValue);
    printf("  Potential Retail Value   : %.2f\n", retailValue);
    printf("  Projected Gross Margin   : %.2f\n", retailValue - costValue);
    uiPrintDivider(62);
    uiPause();
}

void reportsLowStockFlow(const InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("LOW-STOCK PRODUCTS REPORT");

    if (state->productCount == 0) {
        uiInfo("No records found.");
        uiPause();
        return;
    }

    char buf[32];
    int threshold = LOW_STOCK_DEFAULT;
    while (1) {
        if (!uiReadLine("Enter low-stock threshold (Enter for default 10): ", buf, sizeof(buf)) ||
            buf[0] == '\0') {
            break;
        }
        int val = 0;
        char extra = '\0';
        if (sscanf(buf, "%d %c", &val, &extra) != 1 || val < 0) {
            uiError("Invalid threshold. Must be 0 or greater.");
            continue;
        }
        threshold = val;
        break;
    }

    printf("\n  Showing products with quantity <= %d:\n\n", threshold);
    printf("  %-6s %-24s %6s %10s %10s\n",
           "ID", "Name", "Qty", "Buy", "Sell");
    uiPrintDivider(64);

    int found = 0;
    for (int i = 0; i < state->productCount; i++) {
        const Product *p = &state->products[i];
        if (p->quantity <= threshold) {
            printf("  %-6d %-24.24s %6d %10.2f %10.2f\n",
                   p->id, p->name, p->quantity, p->purchasePrice, p->sellingPrice);
            found++;
        }
    }

    if (found == 0) {
        uiInfo("All products are above the low-stock threshold.");
    } else {
        uiPrintDivider(64);
        printf("  Low-stock items found: %d\n", found);
    }
    uiPause();
}

void reportsRecentTransactionsFlow(void)
{
    uiClear();
    uiPrintSectionHeader("RECENT TRANSACTIONS REPORT");

    char buf[32];
    int limit = RECENT_TRANS_DEFAULT;
    while (1) {
        if (!uiReadLine("How many recent transactions? (Enter for default 10): ", buf, sizeof(buf)) ||
            buf[0] == '\0') {
            break;
        }
        int val = 0;
        char extra = '\0';
        if (sscanf(buf, "%d %c", &val, &extra) != 1 || val <= 0) {
            uiError("Invalid number. Must be greater than 0.");
            continue;
        }
        limit = val;
        break;
    }

    Transaction *list = (Transaction *)calloc(MAX_TRANSACTIONS, sizeof(Transaction));
    if (list == NULL) {
        uiError("Memory allocation failed.");
        uiPause();
        return;
    }

    int count = 0;
    if (!storageLoadTransactions(list, MAX_TRANSACTIONS, &count) || count == 0) {
        free(list);
        uiInfo("No records found.");
        uiPause();
        return;
    }

    printf("\n  %-7s %-10s %-8s %6s %10s %12s %-16s\n",
           "TransID", "Type", "ProdID", "Qty", "UnitPrice", "Total", "Date/Time");
    uiPrintDivider(76);

    int printed = 0;
    for (int i = count - 1; i >= 0 && printed < limit; i--, printed++) {
        const char *typeStr = (list[i].type == 'P') ? "Purchase" : "Sale";
        printf("  %-7d %-10s %-8d %6d %10.2f %12.2f %-16s\n",
               list[i].transId, typeStr, list[i].productId, list[i].quantity,
               list[i].unitPrice, list[i].totalAmount, list[i].dateTime);
    }

    uiPrintDivider(76);
    printf("  Showing %d of %d total transaction(s) (newest first).\n", printed, count);

    free(list);
    uiPause();
}

void reportsMenu(const InventoryState *state)
{
    while (1) {
        uiClear();
        uiPrintBanner("REPORTS & ANALYTICS", "Stock Value, Low Stock & Transactions");
        printf("  1. Total Stock Value\n");
        printf("  2. Low-Stock Products\n");
        printf("  3. Recent Transactions (Newest First)\n");
        printf("  4. Full Transaction History (Audit Trail)\n");
        printf("  0. Back to Main Menu\n\n");

        int choice = uiReadMenuChoice("Enter your choice: ");
        if (choice < 0) {
            uiError("Invalid choice.");
            uiPause();
            continue;
        }

        switch (choice) {
            case 1: reportsStockValueFlow(state); break;
            case 2: reportsLowStockFlow(state); break;
            case 3: reportsRecentTransactionsFlow(); break;
            case 4: transactionsViewHistory(); break;
            case 0: return;
            default:
                uiError("Invalid option. Please select 0-4.");
                uiPause();
                break;
        }
    }
}
