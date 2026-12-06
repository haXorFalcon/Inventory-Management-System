#include "storage.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

/* Create the data/ folder if it does not exist yet */
static int ensureDataDir(void)
{
#ifdef _WIN32
    if (_mkdir(DATA_DIR) != 0 && errno != EEXIST) {
        return 0;
    }
#else
    if (mkdir(DATA_DIR, 0755) != 0 && errno != EEXIST) {
        return 0;
    }
#endif
    return 1;
}

/* Create an empty binary file if it is missing */
static int ensureFileExists(const char *path)
{
    FILE *fp = fopen(path, "rb");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }

    fp = fopen(path, "wb");
    if (fp == NULL) {
        return 0;
    }
    fclose(fp);
    return 1;
}

/* Initialize state and load saved products, suppliers, and transaction ID */
int storageInit(InventoryState *state)
{
    if (state == NULL) return 0;

    memset(state, 0, sizeof(InventoryState));
    state->nextTransId = 1;

    if (!ensureDataDir()) {
        return 0;
    }

    if (!ensureFileExists(PRODUCTS_FILE) ||
        !ensureFileExists(SUPPLIERS_FILE) ||
        !ensureFileExists(TRANSACTIONS_FILE)) {
        return 0;
    }

    if (!storageLoadProducts(state) || !storageLoadSuppliers(state)) {
        return 0;
    }

    state->nextTransId = storageGetNextTransId();
    return 1;
}

/* Reset state counters on exit */
void storageFree(InventoryState *state)
{
    if (state == NULL) return;
    state->productCount = 0;
    state->supplierCount = 0;
}

/* Load all products from data/products.dat into the array */
int storageLoadProducts(InventoryState *state)
{
    FILE *fp = fopen(PRODUCTS_FILE, "rb");
    if (fp == NULL) return 0;

    state->productCount = (int)fread(state->products, sizeof(Product),
                                     MAX_PRODUCTS, fp);
    fclose(fp);
    return 1;
}

/* Save all products from the array into data/products.dat */
int storageSaveProducts(const InventoryState *state)
{
    FILE *fp = fopen(PRODUCTS_FILE, "wb");
    if (fp == NULL) return 0;

    if (state->productCount > 0) {
        size_t written = fwrite(state->products, sizeof(Product),
                                (size_t)state->productCount, fp);
        if (written != (size_t)state->productCount) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

/* Load all suppliers from data/suppliers.dat into the array */
int storageLoadSuppliers(InventoryState *state)
{
    FILE *fp = fopen(SUPPLIERS_FILE, "rb");
    if (fp == NULL) return 0;

    state->supplierCount = (int)fread(state->suppliers, sizeof(Supplier),
                                      MAX_SUPPLIERS, fp);
    fclose(fp);
    return 1;
}

/* Save all suppliers from the array into data/suppliers.dat */
int storageSaveSuppliers(const InventoryState *state)
{
    FILE *fp = fopen(SUPPLIERS_FILE, "wb");
    if (fp == NULL) return 0;

    if (state->supplierCount > 0) {
        size_t written = fwrite(state->suppliers, sizeof(Supplier),
                                (size_t)state->supplierCount, fp);
        if (written != (size_t)state->supplierCount) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

/* Find the next sequential transaction ID by reading existing records */
int storageGetNextTransId(void)
{
    FILE *fp = fopen(TRANSACTIONS_FILE, "rb");
    if (fp == NULL) return 1;

    Transaction temp;
    int lastId = 0;
    while (fread(&temp, sizeof(Transaction), 1, fp) == 1) {
        lastId = temp.transId;
    }

    fclose(fp);
    return lastId + 1;
}

/* Append one transaction record to the end of data/transactions.dat */
int storageAppendTransaction(const Transaction *trans)
{
    if (trans == NULL) return 0;

    FILE *fp = fopen(TRANSACTIONS_FILE, "ab");
    if (fp == NULL) return 0;

    size_t written = fwrite(trans, sizeof(Transaction), 1, fp);
    fclose(fp);
    return (written == 1);
}

/* Load all transactions from data/transactions.dat into outList */
int storageLoadTransactions(Transaction *outList, int maxCount, int *outCount)
{
    if (outList == NULL || outCount == NULL || maxCount <= 0) return 0;

    *outCount = 0;
    FILE *fp = fopen(TRANSACTIONS_FILE, "rb");
    if (fp == NULL) return 0;

    *outCount = (int)fread(outList, sizeof(Transaction), (size_t)maxCount, fp);
    fclose(fp);
    return 1;
}

/* Save both products and suppliers files */
int storageSaveAll(const InventoryState *state)
{
    return storageSaveProducts(state) && storageSaveSuppliers(state);
}
