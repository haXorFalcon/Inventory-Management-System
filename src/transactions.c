#include "transactions.h"
#include "products.h"
#include "storage.h"
#include "suppliers.h"
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int transactionStockIn(InventoryState *state, int productId, int qty,
                       int supplierId, Transaction *outTrans)
{
    if (state == NULL || qty <= 0) return -1;

    int idx = productFindIndexById(state, productId);
    if (idx == -1) return -2;

    Product *p = &state->products[idx];
    int oldQty = p->quantity;
    int oldSupp = p->supplierId;

    p->quantity += qty;
    if (supplierId > 0) {
        p->supplierId = supplierId;
    }

    if (!storageSaveProducts(state)) {
        p->quantity = oldQty;
        p->supplierId = oldSupp;
        return -3;
    }

    Transaction t;
    memset(&t, 0, sizeof(t));
    t.transId = state->nextTransId;
    t.type = 'P';
    t.productId = productId;
    t.quantity = qty;
    t.unitPrice = p->purchasePrice;
    t.totalAmount = (float)qty * p->purchasePrice;
    uiGetCurrentDateTime(t.dateTime, sizeof(t.dateTime));

    if (!storageAppendTransaction(&t)) {
        p->quantity = oldQty;
        p->supplierId = oldSupp;
        storageSaveProducts(state);
        return -4;
    }

    state->nextTransId++;
    if (outTrans != NULL) {
        *outTrans = t;
    }
    return 0;
}

int transactionStockOut(InventoryState *state, int productId, int qty,
                        Transaction *outTrans)
{
    if (state == NULL || qty <= 0) return -1;

    int idx = productFindIndexById(state, productId);
    if (idx == -1) return -2;

    Product *p = &state->products[idx];
    if (qty > p->quantity) {
        return -3; /* Insufficient stock */
    }

    int oldQty = p->quantity;
    p->quantity -= qty;

    if (!storageSaveProducts(state)) {
        p->quantity = oldQty;
        return -4;
    }

    Transaction t;
    memset(&t, 0, sizeof(t));
    t.transId = state->nextTransId;
    t.type = 'S';
    t.productId = productId;
    t.quantity = qty;
    t.unitPrice = p->sellingPrice;
    t.totalAmount = (float)qty * p->sellingPrice;
    uiGetCurrentDateTime(t.dateTime, sizeof(t.dateTime));

    if (!storageAppendTransaction(&t)) {
        p->quantity = oldQty;
        storageSaveProducts(state);
        return -5;
    }

    state->nextTransId++;
    if (outTrans != NULL) {
        *outTrans = t;
    }
    return 0;
}

void transactionsStockInFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("STOCK IN (NEW SHIPMENT)");

    int prodId = 0;
    int idx = -1;
    while (1) {
        if (!uiReadNonNegativeInt("Enter Product ID (0 to cancel): ", &prodId)) {
            uiError("Invalid Product ID. Must be a positive integer.");
            continue;
        }
        if (prodId == 0) return;

        idx = productFindIndexById(state, prodId);
        if (idx == -1) {
            uiWarning("Product ID not found in inventory.");
            if (uiConfirm("Would you like to add a new product first? (y/n): ")) {
                productsAddFlow(state);
                idx = productFindIndexById(state, prodId);
                if (idx == -1) {
                    continue;
                }
            } else {
                continue;
            }
        }
        break;
    }

    Product *p = &state->products[idx];
    printf("\n  Product : %s (Current Stock: %d, Buy Price: %.2f)\n\n",
           p->name, p->quantity, p->purchasePrice);

    int qty = 0;
    while (!uiReadPositiveInt("Received Quantity (> 0): ", &qty)) {
        uiError("Invalid quantity. Must be greater than 0.");
    }

    int suppId = 0;
    while (!uiReadNonNegativeInt("Supplier ID (0 if none): ", &suppId)) {
        uiError("Invalid supplier ID. Must be 0 or greater.");
    }
    if (suppId > 0 && supplierFindIndexById(state, suppId) == -1) {
        uiWarning("Supplier ID not found in suppliers list. Recording without supplier link.");
        suppId = 0;
    }

    Transaction t;
    int rc = transactionStockIn(state, prodId, qty, suppId, &t);
    if (rc == 0) {
        char msg[128];
        snprintf(msg, sizeof(msg),
                 "Stock updated! New Qty: %d | Purchase Total: %.2f | Trans ID: #%d",
                 p->quantity, t.totalAmount, t.transId);
        uiSuccess(msg);
    } else {
        uiError("Failed to record stock-in transaction.");
    }
    uiPause();
}

void transactionsStockOutFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("STOCK OUT (SALE)");

    if (state->productCount == 0) {
        uiInfo("No products available in inventory.");
        uiPause();
        return;
    }

    int prodId = 0;
    int idx = -1;
    while (1) {
        if (!uiReadNonNegativeInt("Enter Product ID (0 to cancel): ", &prodId)) {
            uiError("Invalid Product ID. Must be a positive integer.");
            continue;
        }
        if (prodId == 0) return;
        idx = productFindIndexById(state, prodId);
        if (idx == -1) {
            uiError("Invalid ID. Product not found. Try again.");
            continue;
        }
        break;
    }

    Product *p = &state->products[idx];
    printf("\n  Product : %s (Available Stock: %d, Sell Price: %.2f)\n\n",
           p->name, p->quantity, p->sellingPrice);

    int qty = 0;
    Transaction t;
    while (1) {
        if (!uiReadNonNegativeInt("Sale Quantity (> 0, 0 to cancel): ", &qty)) {
            uiError("Invalid quantity. Must be greater than 0.");
            continue;
        }
        if (qty == 0) return;

        int rc = transactionStockOut(state, prodId, qty, &t);
        if (rc == -3) {
            char errMsg[96];
            snprintf(errMsg, sizeof(errMsg),
                     "Insufficient stock! Available: %d. Please re-enter quantity.",
                     p->quantity);
            uiError(errMsg);
            continue;
        } else if (rc == 0) {
            char msg[128];
            snprintf(msg, sizeof(msg),
                     "Sale recorded! Total Amount: %.2f | Remaining Qty: %d | Trans ID: #%d",
                     t.totalAmount, p->quantity, t.transId);
            uiSuccess(msg);
            break;
        } else {
            uiError("Failed to record sale transaction.");
            break;
        }
    }
    uiPause();
}

void transactionsViewHistory(void)
{
    uiClear();
    uiPrintSectionHeader("TRANSACTION HISTORY (AUDIT TRAIL)");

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

    printf("  %-7s %-10s %-8s %6s %10s %12s %-16s\n",
           "TransID", "Type", "ProdID", "Qty", "UnitPrice", "Total", "Date/Time");
    uiPrintDivider(76);

    for (int i = count - 1; i >= 0; i--) {
        const char *typeStr = (list[i].type == 'P') ? "Purchase" : "Sale";
        printf("  %-7d %-10s %-8d %6d %10.2f %12.2f %-16s\n",
               list[i].transId, typeStr, list[i].productId, list[i].quantity,
               list[i].unitPrice, list[i].totalAmount, list[i].dateTime);
    }

    uiPrintDivider(76);
    printf("  Total Transactions: %d (newest first, read-only audit trail)\n", count);

    free(list);
    uiPause();
}
