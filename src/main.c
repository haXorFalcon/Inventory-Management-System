#include "auth.h"
#include "models.h"
#include "products.h"
#include "reports.h"
#include "storage.h"
#include "suppliers.h"
#include "transactions.h"
#include "ui.h"

#include <stdio.h>

static void printMainMenu(UserRole role, const InventoryState *state)
{
    char subtitle[80];
    snprintf(subtitle, sizeof(subtitle),
             "Role: %-15s | Products: %d | Suppliers: %d",
             authRoleName(role), state->productCount, state->supplierCount);

    uiClear();
    uiPrintBanner("INVENTORY MANAGEMENT SYSTEM", subtitle);

    printf("  1. Product Management       %s\n",
           (role == ROLE_ADMIN) ? "" : "[Admin Only]");
    printf("  2. Stock In (New Shipment)  %s\n",
           (role == ROLE_ADMIN) ? "" : "[Admin Only]");
    printf("  3. Stock Out (Sale)         %s\n",
           (role == ROLE_ADMIN || role == ROLE_STAFF) ? "" : "[Admin/Staff]");
    printf("  4. Search Product\n");
    printf("  5. View All Products\n");
    printf("  6. Supplier Management      %s\n",
           (role == ROLE_ADMIN) ? "" : "[Admin Only]");
    printf("  7. Reports                  %s\n",
           (role == ROLE_ADMIN || role == ROLE_MANAGEMENT) ? "" : "[Admin/Mgmt]");
    printf("  8. Exit\n");
    printf("  9. Switch User (Logout)\n\n");
    uiPrintDivider(62);
}

static void denyAccess(const char *requiredRole)
{
    char msg[96];
    snprintf(msg, sizeof(msg),
             "Access denied. %s privileges required.", requiredRole);
    uiError(msg);
    uiPause();
}

int main(void)
{
    /* 1. Set up terminal colors/UTF-8 and load saved data files */
    uiInit();

    static InventoryState state;
    if (!storageInit(&state)) {
        uiError("Failed to initialize storage in data/ directory.");
        return 1;
    }

    /* 2. Ask user to log in (exits after 3 failed attempts) */
    UserRole role = authLogin();
    if (role == ROLE_NONE) {
        storageFree(&state);
        return 1;
    }

    /* 3. Run the main menu loop until the user chooses Exit */
    int running = 1;
    while (running) {
        printMainMenu(role, &state);

        int choice = uiReadMenuChoice("Enter your choice: ");
        if (choice < 0) {
            uiError("Invalid input. Please press a number key (1-9).");
            uiPause();
            continue;
        }

        switch (choice) {
            case 1:
                if (role == ROLE_ADMIN) productsMenu(&state);
                else denyAccess("Administrator");
                break;

            case 2:
                if (role == ROLE_ADMIN) transactionsStockInFlow(&state);
                else denyAccess("Administrator");
                break;

            case 3:
                if (role == ROLE_ADMIN || role == ROLE_STAFF) transactionsStockOutFlow(&state);
                else denyAccess("Administrator or Store Staff");
                break;

            case 4:
                productsSearchFlow(&state);
                break;

            case 5:
                productsViewAll(&state);
                break;

            case 6:
                if (role == ROLE_ADMIN) suppliersMenu(&state);
                else denyAccess("Administrator");
                break;

            case 7:
                if (role == ROLE_ADMIN || role == ROLE_MANAGEMENT) reportsMenu(&state);
                else denyAccess("Administrator or Management");
                break;

            case 8:
                if (!storageSaveAll(&state)) {
                    uiWarning("Warning: Could not save all data files on exit.");
                } else {
                    uiSuccess("All data saved. Goodbye!");
                }
                running = 0;
                break;

            case 9:
                storageSaveAll(&state);
                role = authLogin();
                if (role == ROLE_NONE) {
                    running = 0;
                }
                break;

            default:
                uiError("Invalid choice. Please select 1-9.");
                uiPause();
                break;
        }
    }

    storageFree(&state);
    return 0;
}
