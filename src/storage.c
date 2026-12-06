#include "storage.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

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

int storageInit(InventoryState *state)
{
    if (state == NULL) return 0;

    state->products = (Product *)calloc(MAX_PRODUCTS, sizeof(Product));
    state->suppliers = (Supplier *)calloc(MAX_SUPPLIERS, sizeof(Supplier));
    state->productCount = 0;
    state->supplierCount = 0;
    state->nextTransId = 1;

    if (state->products == NULL || state->suppliers == NULL) {
        storageFree(state);
        return 0;
    }

    if (!ensureDataDir()) {
        storageFree(state);
        return 0;
    }

    if (!ensureFileExists(PRODUCTS_FILE) ||
        !ensureFileExists(SUPPLIERS_FILE) ||
        !ensureFileExists(TRANSACTIONS_FILE)) {
        storageFree(state);
        return 0;
    }

    if (!storageLoadProducts(state) || !storageLoadSuppliers(state)) {
        storageFree(state);
        return 0;
    }

    state->nextTransId = storageGetNextTransId();
    return 1;
}

void storageFree(InventoryState *state)
{
    if (state == NULL) return;
    free(state->products);
    free(state->suppliers);
    state->products = NULL;
    state->suppliers = NULL;
    state->productCount = 0;
    state->supplierCount = 0;
}

int storageLoadProducts(InventoryState *state)
{
    FILE *fp = fopen(PRODUCTS_FILE, "rb");
    if (fp == NULL) return 0;

    state->productCount = (int)fread(state->products, sizeof(Product),
                                     MAX_PRODUCTS, fp);
    fclose(fp);
    return 1;
}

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

int storageLoadSuppliers(InventoryState *state)
{
    FILE *fp = fopen(SUPPLIERS_FILE, "rb");
    if (fp == NULL) return 0;

    state->supplierCount = (int)fread(state->suppliers, sizeof(Supplier),
                                      MAX_SUPPLIERS, fp);
    fclose(fp);
    return 1;
}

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

int storageGetNextTransId(void)
{
    FILE *fp = fopen(TRANSACTIONS_FILE, "rb");
    if (fp == NULL) return 1;

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 1;
    }

    long size = ftell(fp);
    if (size < (long)sizeof(Transaction)) {
        fclose(fp);
        return 1;
    }

    if (fseek(fp, -(long)sizeof(Transaction), SEEK_END) != 0) {
        fclose(fp);
        return 1;
    }

    Transaction last;
    if (fread(&last, sizeof(Transaction), 1, fp) != 1) {
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return (last.transId >= 1) ? (last.transId + 1) : 1;
}

int storageAppendTransaction(const Transaction *trans)
{
    if (trans == NULL) return 0;

    FILE *fp = fopen(TRANSACTIONS_FILE, "ab");
    if (fp == NULL) return 0;

    size_t written = fwrite(trans, sizeof(Transaction), 1, fp);
    fclose(fp);
    return (written == 1);
}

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

int storageSaveAll(const InventoryState *state)
{
    return storageSaveProducts(state) && storageSaveSuppliers(state);
}
