#include "auth.h"
#include "models.h"
#include "products.h"
#include "reports.h"
#include "storage.h"
#include "suppliers.h"
#include "transactions.h"
#include "ui.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void cleanDataFiles(void)
{
    remove(PRODUCTS_FILE);
    remove(SUPPLIERS_FILE);
    remove(TRANSACTIONS_FILE);
}

static void test_tc01_auth(void)
{
    UserRole role = ROLE_NONE;
    assert(authVerifyCredentials("admin", "admin123", &role) == 1);
    assert(role == ROLE_ADMIN);
    assert(authVerifyCredentials("admin2", "admin456", &role) == 1);
    assert(role == ROLE_ADMIN);
    assert(authVerifyCredentials("admin3", "admin789", &role) == 1);
    assert(role == ROLE_ADMIN);

    assert(authVerifyCredentials("staff", "staff123", &role) == 1);
    assert(role == ROLE_STAFF);
    assert(authVerifyCredentials("staff2", "staff456", &role) == 1);
    assert(role == ROLE_STAFF);
    assert(authVerifyCredentials("staff3", "staff789", &role) == 1);
    assert(role == ROLE_STAFF);

    assert(authVerifyCredentials("manager", "manager123", &role) == 1);
    assert(role == ROLE_MANAGEMENT);
    assert(authVerifyCredentials("manager2", "manager456", &role) == 1);
    assert(role == ROLE_MANAGEMENT);
    assert(authVerifyCredentials("manager3", "manager789", &role) == 1);
    assert(role == ROLE_MANAGEMENT);

    assert(authVerifyCredentials("admin", "wrong", &role) == 0);
    assert(authVerifyCredentials("unknown", "admin123", &role) == 0);
    printf("  [PASS] TC-01: Authentication & role verification\n");
}

static void test_tc02_tc03_tc04_products_and_search(InventoryState *state)
{
    Product p1 = {101, "Rice 5kg", 45, 320.0f, 360.0f, 1};
    Product p2 = {102, "Cooking Oil 1L", 8, 150.0f, 175.0f, 0};

    assert(productAdd(state, &p1) == 0);
    assert(productAdd(state, &p2) == 0);
    /* Duplicate ID rejected */
    assert(productAdd(state, &p1) == -5);
    /* Invalid negative qty or non-positive price rejected */
    Product bad = {103, "Bad", -1, 10.0f, 12.0f, 0};
    assert(productAdd(state, &bad) == -4);

    /* Update */
    assert(productUpdate(state, 101, "Rice Premium 5kg", 50, 330.0f, 380.0f, 1) == 0);
    int idx = productFindIndexById(state, 101);
    assert(idx != -1);
    assert(strcmp(state->products[idx].name, "Rice Premium 5kg") == 0);
    assert(state->products[idx].quantity == 50);

    /* Case-insensitive partial search */
    assert(uiContainsIgnoreCase("Cooking Oil 1L", "cooking") == 1);
    assert(uiContainsIgnoreCase("Cooking Oil 1L", "OIL") == 1);
    assert(uiContainsIgnoreCase("Cooking Oil 1L", "Sugar") == 0);

    /* Delete */
    assert(productDelete(state, 102) == 0);
    assert(productFindIndexById(state, 102) == -1);
    assert(productAdd(state, &p2) == 0); /* Restore for later tests */

    printf("  [PASS] TC-02, TC-03, TC-04: Product CRUD, validation & search\n");
}

static void test_tc07_suppliers(InventoryState *state)
{
    Supplier s1 = {1, "Acme Foods", "01700000001", "acme@example.com", "Dhaka"};
    assert(supplierAdd(state, &s1) == 0);
    assert(supplierAdd(state, &s1) == -4); /* Duplicate ID */

    assert(supplierUpdate(state, 1, "Acme Foods Ltd", "01700000002",
                          "sales@acme.com", "Chattogram") == 0);
    int idx = supplierFindIndexById(state, 1);
    assert(idx != -1);
    assert(strcmp(state->suppliers[idx].name, "Acme Foods Ltd") == 0);

    printf("  [PASS] TC-07: Supplier CRUD & duplicate rejection\n");
}

static void test_tc05_tc06_tc08_transactions(InventoryState *state)
{
    Transaction t;
    /* Stock In */
    assert(transactionStockIn(state, 102, 12, 1, &t) == 0);
    assert(t.type == 'P');
    assert(t.quantity == 12);
    assert(fabs(t.totalAmount - 1800.0f) < 0.01f);
    assert(state->products[productFindIndexById(state, 102)].quantity == 20);

    /* Stock Out valid */
    assert(transactionStockOut(state, 102, 5, &t) == 0);
    assert(t.type == 'S');
    assert(t.quantity == 5);
    assert(fabs(t.totalAmount - 875.0f) < 0.01f);
    assert(state->products[productFindIndexById(state, 102)].quantity == 15);

    /* Stock Out oversell blocked */
    assert(transactionStockOut(state, 102, 100, &t) == -3);
    assert(state->products[productFindIndexById(state, 102)].quantity == 15);

    /* Verify append-only transaction log */
    Transaction list[16];
    int count = 0;
    assert(storageLoadTransactions(list, 16, &count) == 1);
    assert(count == 2);
    assert(list[0].transId == 1 && list[1].transId == 2);

    printf("  [PASS] TC-05, TC-06, TC-08: Stock In, Stock Out, oversell block & audit trail\n");
}

static void test_tc09_tc10_reports_and_persistence(void)
{
    static InventoryState reloaded;
    assert(storageInit(&reloaded) == 1);

    assert(reloaded.productCount == 2);
    assert(reloaded.supplierCount == 1);
    assert(reloaded.nextTransId == 3);

    /* 101: 50 * 330 = 16500; 102: 15 * 150 = 2250 -> total = 18750 */
    double val = reportsCalculateTotalStockValue(&reloaded);
    assert(fabs(val - 18750.0) < 0.01);
    assert(reportsCountLowStock(&reloaded, 10) == 0);
    assert(reportsCountLowStock(&reloaded, 15) == 1);

    storageFree(&reloaded);
    printf("  [PASS] TC-09, TC-10: Reports & binary file persistence\n");
}

static void test_nfr_scale_5000_products(void)
{
    cleanDataFiles();
    static InventoryState state;
    assert(storageInit(&state) == 1);

    clock_t start = clock();
    for (int i = 1; i <= MAX_PRODUCTS; i++) {
        Product p;
        p.id = i;
        snprintf(p.name, sizeof(p.name), "Item_%04d", i);
        p.quantity = i % 25;
        p.purchasePrice = 10.0f;
        p.sellingPrice = 15.0f;
        p.supplierId = 0;
        state.products[state.productCount++] = p;
    }
    assert(storageSaveProducts(&state) == 1);

    int idx = productFindIndexById(&state, 4999);
    assert(idx == 4998);
    double val = reportsCalculateTotalStockValue(&state);
    assert(val > 0.0);

    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    assert(elapsed < 1.0);

    storageFree(&state);
    cleanDataFiles();
    printf("  [PASS] NFR-1, NFR-8: 5,000 products save/search/report in %.4f s (< 1.0s)\n",
           elapsed);
}

int main(void)
{
    printf("\nRunning IMS Automated Test Suite...\n");
    cleanDataFiles();

    static InventoryState state;
    assert(storageInit(&state) == 1);

    test_tc01_auth();
    test_tc02_tc03_tc04_products_and_search(&state);
    test_tc07_suppliers(&state);
    test_tc05_tc06_tc08_transactions(&state);
    storageFree(&state);

    test_tc09_tc10_reports_and_persistence();
    test_nfr_scale_5000_products();

    printf("\nAll tests passed successfully!\n");
    return 0;
}
