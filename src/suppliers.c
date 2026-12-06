#include "suppliers.h"
#include "storage.h"
#include "ui.h"

#include <stdio.h>
#include <string.h>

/* Copy a string safely without overflowing the destination buffer */
static void copyText(char *dest, const char *src, int maxSize)
{
    strncpy(dest, src, (size_t)(maxSize - 1));
    dest[maxSize - 1] = '\0';
}

/* Return the array index of a supplier by ID, or -1 if not found */
int supplierFindIndexById(const InventoryState *state, int id)
{
    if (state == NULL) return -1;
    for (int i = 0; i < state->supplierCount; i++) {
        if (state->suppliers[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Validate and add a new supplier, then save to suppliers.dat */
int supplierAdd(InventoryState *state, const Supplier *s)
{
    if (state == NULL || s == NULL) return -1;
    if (state->supplierCount >= MAX_SUPPLIERS) return -2;
    if (s->id <= 0 || s->name[0] == '\0') return -3;
    if (supplierFindIndexById(state, s->id) != -1) return -4; /* Duplicate ID */

    state->suppliers[state->supplierCount] = *s;
    state->supplierCount++;

    if (!storageSaveSuppliers(state)) {
        state->supplierCount--;
        return -5;
    }
    return 0;
}

/* Update an existing supplier's fields and save to suppliers.dat */
int supplierUpdate(InventoryState *state, int id, const char *name,
                   const char *phone, const char *email, const char *address)
{
    int idx = supplierFindIndexById(state, id);
    if (idx == -1) return -1;
    if (name == NULL || name[0] == '\0') return -2;

    Supplier *s = &state->suppliers[idx];
    copyText(s->name, name, (int)sizeof(s->name));
    if (phone != NULL)   copyText(s->phone, phone, (int)sizeof(s->phone));
    if (email != NULL)   copyText(s->email, email, (int)sizeof(s->email));
    if (address != NULL) copyText(s->address, address, (int)sizeof(s->address));

    if (!storageSaveSuppliers(state)) {
        return -3;
    }
    return 0;
}

/* Delete a supplier by ID and unlink any products referencing it */
int supplierDelete(InventoryState *state, int id)
{
    int idx = supplierFindIndexById(state, id);
    if (idx == -1) return -1;

    for (int i = idx; i < state->supplierCount - 1; i++) {
        state->suppliers[i] = state->suppliers[i + 1];
    }
    state->supplierCount--;

    if (!storageSaveSuppliers(state)) {
        return -2;
    }

    /* Reset supplierId to 0 for any products linked to the deleted supplier */
    int productsModified = 0;
    for (int i = 0; i < state->productCount; i++) {
        if (state->products[i].supplierId == id) {
            state->products[i].supplierId = 0;
            productsModified = 1;
        }
    }
    if (productsModified) {
        storageSaveProducts(state);
    }

    return 0;
}

static void printSupplierHeader(void)
{
    printf("  %-5s %-18s %-14s %-20s %-20s\n",
           "ID", "Name", "Phone", "Email", "Address");
    uiPrintDivider(80);
}

static void printSupplierRow(const Supplier *s)
{
    printf("  %-5d %-18.18s %-14.14s %-20.20s %-20.20s\n",
           s->id, s->name, s->phone, s->email, s->address);
}

void suppliersAddFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("ADD NEW SUPPLIER");

    if (state->supplierCount >= MAX_SUPPLIERS) {
        uiError("Supplier capacity limit reached.");
        uiPause();
        return;
    }

    Supplier s;
    memset(&s, 0, sizeof(s));

    while (1) {
        if (!uiReadNonNegativeInt("Supplier ID (positive int, 0 to cancel): ", &s.id)) {
            uiError("Invalid ID. Must be a positive integer.");
            continue;
        }
        if (s.id == 0) return;
        if (supplierFindIndexById(state, s.id) != -1) {
            uiError("Duplicate ID! A supplier with this ID already exists.");
            continue;
        }
        break;
    }

    while (!uiReadLine("Supplier Name             : ", s.name, sizeof(s.name)) ||
           s.name[0] == '\0') {
        uiError("Supplier name cannot be empty.");
    }
    uiReadLine("Phone                     : ", s.phone, sizeof(s.phone));
    uiReadLine("Email                     : ", s.email, sizeof(s.email));
    uiReadLine("Address                   : ", s.address, sizeof(s.address));

    if (supplierAdd(state, &s) == 0) {
        uiSuccess("Supplier added successfully.");
    } else {
        uiError("Failed to save supplier.");
    }
    uiPause();
}

void suppliersUpdateFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("UPDATE SUPPLIER");

    int id = 0;
    int idx = -1;
    while (1) {
        if (!uiReadNonNegativeInt("Enter Supplier ID to update (0 to cancel): ", &id)) {
            uiError("Invalid ID. Must be a positive integer.");
            continue;
        }
        if (id == 0) return;
        idx = supplierFindIndexById(state, id);
        if (idx == -1) {
            uiError("Invalid ID. Supplier not found. Try again.");
            continue;
        }
        break;
    }

    Supplier cur = state->suppliers[idx];
    printf("\n  Current Details:\n");
    printSupplierHeader();
    printSupplierRow(&cur);
    printf("\n  Enter new values (press Enter to keep current):\n\n");

    char buf[100];
    char name[50], phone[20], email[50], address[100];

    copyText(name, cur.name, (int)sizeof(name));
    copyText(phone, cur.phone, (int)sizeof(phone));
    copyText(email, cur.email, (int)sizeof(email));
    copyText(address, cur.address, (int)sizeof(address));

    if (uiReadLine("New Name   : ", buf, sizeof(buf)) && buf[0] != '\0') {
        copyText(name, buf, (int)sizeof(name));
    }
    if (uiReadLine("New Phone  : ", buf, sizeof(buf)) && buf[0] != '\0') {
        copyText(phone, buf, (int)sizeof(phone));
    }
    if (uiReadLine("New Email  : ", buf, sizeof(buf)) && buf[0] != '\0') {
        copyText(email, buf, (int)sizeof(email));
    }
    if (uiReadLine("New Address: ", buf, sizeof(buf)) && buf[0] != '\0') {
        copyText(address, buf, (int)sizeof(address));
    }

    if (supplierUpdate(state, id, name, phone, email, address) == 0) {
        uiSuccess("Supplier updated successfully.");
    } else {
        uiError("Failed to update supplier.");
    }
    uiPause();
}

void suppliersDeleteFlow(InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("DELETE SUPPLIER");

    int id = 0;
    int idx = -1;
    while (1) {
        if (!uiReadNonNegativeInt("Enter Supplier ID to delete (0 to cancel): ", &id)) {
            uiError("Invalid ID. Must be a positive integer.");
            continue;
        }
        if (id == 0) return;
        idx = supplierFindIndexById(state, id);
        if (idx == -1) {
            uiError("Invalid ID. Supplier not found. Try again.");
            continue;
        }
        break;
    }

    printf("\n");
    printSupplierHeader();
    printSupplierRow(&state->suppliers[idx]);
    printf("\n");

    if (!uiConfirm("Are you sure you want to delete this supplier? (y/n): ")) {
        uiInfo("Deletion cancelled.");
        uiPause();
        return;
    }

    if (supplierDelete(state, id) == 0) {
        uiSuccess("Supplier deleted successfully.");
    } else {
        uiError("Failed to delete supplier.");
    }
    uiPause();
}

void suppliersViewAll(const InventoryState *state)
{
    uiClear();
    uiPrintSectionHeader("ALL SUPPLIERS");

    if (state->supplierCount == 0) {
        uiInfo("No suppliers recorded.");
        uiPause();
        return;
    }

    printSupplierHeader();
    for (int i = 0; i < state->supplierCount; i++) {
        printSupplierRow(&state->suppliers[i]);
    }
    uiPrintDivider(80);
    printf("  Total Suppliers: %d\n", state->supplierCount);
    uiPause();
}

void suppliersMenu(InventoryState *state)
{
    while (1) {
        uiClear();
        uiPrintBanner("SUPPLIER MANAGEMENT", "Add, Update, Delete & View Suppliers");
        printf("  1. Add Supplier\n");
        printf("  2. Update Supplier\n");
        printf("  3. Delete Supplier\n");
        printf("  4. View All Suppliers\n");
        printf("  0. Back to Main Menu\n\n");

        int choice = uiReadMenuChoice("Enter your choice: ");
        if (choice < 0) {
            uiError("Invalid choice.");
            uiPause();
            continue;
        }

        switch (choice) {
            case 1: suppliersAddFlow(state); break;
            case 2: suppliersUpdateFlow(state); break;
            case 3: suppliersDeleteFlow(state); break;
            case 4: suppliersViewAll(state); break;
            case 0: return;
            default:
                uiError("Invalid option. Please select 0-4.");
                uiPause();
                break;
        }
    }
}
