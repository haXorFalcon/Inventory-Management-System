#include "products.h"
#include "storage.h"
#include "suppliers.h"
#include "ui.h"

#include <stdio.h>
#include <string.h>

/* Copy a string safely without overflowing the destination buffer */
static void copyText(char *dest, const char *src, int maxSize)
{
    strncpy(dest, src, (size_t)(maxSize - 1));
    dest[maxSize - 1] = '\0';
}

/* Return the array index of a product by ID, or -1 if not found */
int productFindIndexById(const InventoryState *state, int id)
{
    if (state == NULL) return -1;
    for (int i = 0; i < state->productCount; i++) {
        if (state->products[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Validate and add a new product, then save to products.dat (returns 0 on success) */
int productAdd(InventoryState *state, const Product *p)
{
    if (state == NULL || p == NULL) return -1;
    if (state->productCount >= MAX_PRODUCTS) return -2;
    if (p->id <= 0 || p->name[0] == '\0') return -3;
    if (p->quantity < 0 || p->purchasePrice <= 0.0f || p->sellingPrice <= 0.0f) return -4;
    if (productFindIndexById(state, p->id) != -1) return -5; /* Duplicate ID */

    state->products[state->productCount] = *p;
    state->productCount++;

    if (!storageSaveProducts(state)) {
        state->productCount--;
        return -6;
    }
    return 0;
}

/* Update an existing product's fields (except ID) and save to products.dat */
int productUpdate(InventoryState *state, int id, const char *newName,
                  int newQty, float newPurchase, float newSelling, int newSupplierId)
{
    int idx = productFindIndexById(state, id);
    if (idx == -1) return -1;
    if (newName == NULL || newName[0] == '\0') return -2;
    if (newQty < 0 || newPurchase <= 0.0f || newSelling <= 0.0f) return -3;

    Product *p = &state->products[idx];
    copyText(p->name, newName, (int)sizeof(p->name));
    p->quantity = newQty;
    p->purchasePrice = newPurchase;
    p->sellingPrice = newSelling;
    p->supplierId = newSupplierId;

    if (!storageSaveProducts(state)) {
        return -4;
    }
    return 0;
}

/* Delete a product by ID (shifts remaining items left) and save to products.dat */
int productDelete(InventoryState *state, int id)
{
    int idx = productFindIndexById(state, id);
    if (idx == -1) return -1;

    for (int i = idx; i < state->productCount - 1; i++) {
        state->products[i] = state->products[i + 1];
    }
    state->productCount--;

    if (!storageSaveProducts(state)) {
        return -2;
    }
    return 0;
}

static void printProductTableHeader(void)
{
    printf("  %-6s %-22s %6s %2s %10s %10s %8s\n",
           "ID", "Name", "Qty", "", "Buy", "Sell", "SuppID");
    uiPrintDivider(70);
}

static void printProductRow(const Product *p)
{
    const char *flag = (p->quantity <= LOW_STOCK_DEFAULT) ? "*" : " ";
    printf("  %-6d %-22.22s %6d %2s %10.2f %10.2f %8d\n",
           p->id, p->name, p->quantity, flag,
           p->purchasePrice, p->sellingPrice, p->supplierId);
}

void productsAddFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("ADD NEW PRODUCT");

    if (state->productCount >= MAX_PRODUCTS) {
        uiError("Product capacity limit reached.");
        uiPause();
        return;
    }

    Product p;
    memset(&p, 0, sizeof(p));

    while (1) {
        if (!uiReadNonNegativeInt("Product ID (positive int, 0 to cancel): ", &p.id)) {
            uiError("Invalid ID. Must be a positive integer.");
            continue;
        }
        if (p.id == 0) return;
        if (productFindIndexById(state, p.id) != -1) {
            uiError("Duplicate ID! A product with this ID already exists.");
            continue;
        }
        break;
    }

    while (1) {
        if (!uiReadLine("Product Name                 : ", p.name, sizeof(p.name)) ||
            p.name[0] == '\0') {
            uiError("Product name cannot be empty.");
            continue;
        }
        break;
    }

    while (!uiReadNonNegativeInt("Initial Quantity (>= 0)      : ", &p.quantity)) {
        uiError("Invalid quantity. Must be 0 or greater.");
    }

    while (!uiReadPositiveFloat("Purchase Price (> 0)         : ", &p.purchasePrice)) {
        uiError("Invalid purchase price. Must be greater than 0.");
    }

    while (!uiReadPositiveFloat("Selling Price (> 0)          : ", &p.sellingPrice)) {
        uiError("Invalid selling price. Must be greater than 0.");
    }

    while (!uiReadNonNegativeInt("Supplier ID (0 if none)      : ", &p.supplierId)) {
        uiError("Invalid supplier ID. Must be 0 or greater.");
    }
    if (p.supplierId > 0 && supplierFindIndexById(state, p.supplierId) == -1) {
        uiWarning("Supplier ID not found in suppliers list. Saving with 0 (none).");
        p.supplierId = 0;
    }

    int rc = productAdd(state, &p);
    if (rc == 0) {
        uiSuccess("Product added successfully.");
    } else {
        uiError("Failed to save product.");
    }
    uiPause();
}

void productsUpdateFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("UPDATE PRODUCT");

    int id = 0;
    int idx = -1;
    while (1) {
        if (!uiReadNonNegativeInt("Enter Product ID to update (0 to cancel): ", &id)) {
            uiError("Invalid ID. Must be a positive integer.");
            continue;
        }
        if (id == 0) return;
        idx = productFindIndexById(state, id);
        if (idx == -1) {
            uiError("Invalid ID. Product not found. Try again.");
            continue;
        }
        break;
    }

    Product cur = state->products[idx];
    printf("\n  Current Details:\n");
    printProductTableHeader();
    printProductRow(&cur);
    printf("\n  Enter new values (press Enter to keep current value):\n\n");

    char buf[64];
    char newName[50];
    int newQty = cur.quantity;
    float newBuy = cur.purchasePrice;
    float newSell = cur.sellingPrice;
    int newSupp = cur.supplierId;

    copyText(newName, cur.name, (int)sizeof(newName));

    if (uiReadLine("New Name          : ", buf, sizeof(buf)) && buf[0] != '\0') {
        copyText(newName, buf, (int)sizeof(newName));
    }

    while (uiReadLine("New Quantity      : ", buf, sizeof(buf)) && buf[0] != '\0') {
        int q = 0;
        if (sscanf(buf, "%d", &q) != 1 || q < 0) {
            uiError("Invalid quantity. Must be 0 or greater.");
            continue;
        }
        newQty = q;
        break;
    }

    while (uiReadLine("New Purchase Price: ", buf, sizeof(buf)) && buf[0] != '\0') {
        float b = 0.0f;
        if (sscanf(buf, "%f", &b) != 1 || b <= 0.0f) {
            uiError("Invalid purchase price. Must be greater than 0.");
            continue;
        }
        newBuy = b;
        break;
    }

    while (uiReadLine("New Selling Price : ", buf, sizeof(buf)) && buf[0] != '\0') {
        float s = 0.0f;
        if (sscanf(buf, "%f", &s) != 1 || s <= 0.0f) {
            uiError("Invalid selling price. Must be greater than 0.");
            continue;
        }
        newSell = s;
        break;
    }

    while (uiReadLine("New Supplier ID   : ", buf, sizeof(buf)) && buf[0] != '\0') {
        int sid = 0;
        if (sscanf(buf, "%d", &sid) != 1 || sid < 0) {
            uiError("Invalid supplier ID. Must be 0 or greater.");
            continue;
        }
        if (sid > 0 && supplierFindIndexById(state, sid) == -1) {
            uiWarning("Supplier ID not found. Keeping previous supplier ID.");
        } else {
            newSupp = sid;
        }
        break;
    }

    if (productUpdate(state, id, newName, newQty, newBuy, newSell, newSupp) == 0) {
        uiSuccess("Product updated successfully.");
    } else {
        uiError("Failed to update product.");
    }
    uiPause();
}

void productsDeleteFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("DELETE PRODUCT");

    int id = 0;
    int idx = -1;
    while (1) {
        if (!uiReadNonNegativeInt("Enter Product ID to delete (0 to cancel): ", &id)) {
            uiError("Invalid ID. Must be a positive integer.");
            continue;
        }
        if (id == 0) return;
        idx = productFindIndexById(state, id);
        if (idx == -1) {
            uiError("Invalid ID. Product not found. Try again.");
            continue;
        }
        break;
    }

    printf("\n");
    printProductTableHeader();
    printProductRow(&state->products[idx]);
    printf("\n");

    if (!uiConfirm("Are you sure you want to delete this product? (y/n): ")) {
        uiInfo("Deletion cancelled.");
        uiPause();
        return;
    }

    if (productDelete(state, id) == 0) {
        uiSuccess("Product deleted successfully.");
    } else {
        uiError("Failed to delete product.");
    }
    uiPause();
}

void productsViewAll(const InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("ALL PRODUCTS");

    if (state->productCount == 0) {
        uiInfo("No products in inventory.");
        uiPause();
        return;
    }

    printProductTableHeader();
    for (int i = 0; i < state->productCount; i++) {
        printProductRow(&state->products[i]);
    }
    uiPrintDivider(70);
    printf("  Total Products: %d   (* = low stock, <= %d)\n",
           state->productCount, LOW_STOCK_DEFAULT);
    uiPause();
}

void productsSearchFlow(const InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("SEARCH PRODUCT");

    if (state->productCount == 0) {
        uiInfo("Inventory is empty.");
        uiPause();
        return;
    }

    printf("  1. Search by Exact Product ID\n");
    printf("  2. Search by Product Name (partial, case-insensitive)\n");
    printf("  0. Back\n\n");

    int choice = -1;
    while (1) {
        choice = uiReadMenuChoice("Enter choice: ");
        if (choice == 0) return;
        if (choice == 1 || choice == 2) break;
        uiError("Invalid choice. Please press 0, 1, or 2.");
    }

    if (choice == 1) {
        int id = 0;
        while (!uiReadPositiveInt("Enter Product ID: ", &id)) {
            uiError("Invalid ID. Must be a positive integer.");
        }
        int idx = productFindIndexById(state, id);
        if (idx == -1) {
            uiError("Product not found.");
        } else {
            printf("\n");
            printProductTableHeader();
            printProductRow(&state->products[idx]);
        }
    } else if (choice == 2) {
        char query[50];
        while (!uiReadLine("Enter product name keyword: ", query, sizeof(query)) ||
               query[0] == '\0') {
            uiError("Search keyword cannot be empty.");
        }

        int matches = 0;
        for (int i = 0; i < state->productCount; i++) {
            if (uiContainsIgnoreCase(state->products[i].name, query)) {
                if (matches == 0) {
                    printf("\n");
                    printProductTableHeader();
                }
                printProductRow(&state->products[i]);
                matches++;
            }
        }
        if (matches == 0) {
            uiError("Product not found.");
        } else {
            uiPrintDivider(70);
            printf("  Matches found: %d\n", matches);
        }
    }

    uiPause();
}

void productsViewBySupplierFlow(const InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("VIEW PRODUCTS BY SUPPLIER");

    int suppId = 0;
    while (!uiReadNonNegativeInt("Enter Supplier ID (0 for unassigned): ", &suppId)) {
        uiError("Invalid supplier ID. Must be 0 or greater.");
    }

    int matches = 0;
    for (int i = 0; i < state->productCount; i++) {
        if (state->products[i].supplierId == suppId) {
            if (matches == 0) {
                printf("\n");
                printProductTableHeader();
            }
            printProductRow(&state->products[i]);
            matches++;
        }
    }

    if (matches == 0) {
        uiInfo("No products found for this supplier ID.");
    } else {
        uiPrintDivider(70);
        printf("  Total Products for Supplier %d: %d\n", suppId, matches);
    }
    uiPause();
}

void productsMenu(InventoryState *state)
{
    while (1) {
        uiClear();
        uiPrintBanner("PRODUCT MANAGEMENT", "Add, Update, Delete & Filter Products");
        printf("  1. Add Product\n");
        printf("  2. Update Product\n");
        printf("  3. Delete Product\n");
        printf("  4. View Products by Supplier ID\n");
        printf("  0. Back to Main Menu\n\n");

        int choice = uiReadMenuChoice("Enter your choice: ");
        if (choice < 0) {
            uiError("Invalid choice.");
            uiPause();
            continue;
        }

        switch (choice) {
            case 1: productsAddFlow(state); break;
            case 2: productsUpdateFlow(state); break;
            case 3: productsDeleteFlow(state); break;
            case 4: productsViewBySupplierFlow(state); break;
            case 0: return;
            default:
                uiError("Invalid option. Please select 0-4.");
                uiPause();
                break;
        }
    }
}
