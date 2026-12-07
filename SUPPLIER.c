#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#endif

#define MAX_SUPPLIER 100
#define MAX_PRODUCTS 100
#define MAX_REQUESTS 100

// =========================================================================
// STRUCTURES
// =========================================================================
struct Supplier {
    int id;
    char name[30];
    char product[30];
    char email[50];
    char pass[30];
};

struct Product {
    int id;
    char name[30];
    int qty;
    float price;
};

struct SupplyRequest {
    int reqId;
    int supplierId;
    char productName[30];
    int qty;
    char status[20]; // Pending, Completed, Cancelled
};

// =========================================================================
// GLOBAL DATA
// =========================================================================
struct Supplier s[MAX_SUPPLIER] = {
    {201, "Karim", "Keyboard", "", ""},
    {202, "Hasan", "Mouse", "", ""},
    {203, "Rahim", "Monitor", "", ""},
    {204, "Sakib", "Printer", "", ""}
};
int supplierCount = 4;

struct Product products[MAX_PRODUCTS] = {
    {101, "Keyboard", 50, 500},
    {102, "Mouse", 40, 300},
    {103, "Monitor", 20, 8000},
    {104, "Printer", 15, 5000}
};
int productCount = 4;

struct SupplyRequest requests[MAX_REQUESTS] = {
    {501, 201, "Keyboard", 20, "Completed"},
    {502, 202, "Mouse", 30, "Completed"},
    {503, 203, "Monitor", 10, "Pending"},
    {504, 204, "Printer", 15, "Completed"}
};
int requestCount = 4;

int currentSupplierId = -1;
char currentSupplierName[30];

// =========================================================================
// UTILITY FUNCTIONS
// =========================================================================
void clearInput() { int ch; while ((ch = getchar()) != '\n' && ch != EOF); }

// Strict Email Validation (Requires @ and .com / .edu etc)
int validEmail(char email[]) {
    int at = -1, dot = -1;
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == ' ') return 0;
        if (email[i] == '@') { if (at != -1) return 0; at = i; }
        if (email[i] == '.' && at != -1) dot = i;
    }
    if (at <= 0 || dot <= at + 1 || email[dot + 1] == '\0') return 0;
    // Extra check for .com/.net etc
    if (strlen(email + dot + 1) < 2) return 0; 
    return 1;
}

// Password Input (Hides characters with *)
void passwordInput(char p[], int show) {
    int i = 0, ch;
    printf("Password: ");
#ifdef _WIN32
    while ((ch = _getch()) != 13) { // 13 is Enter
        if (ch == 8 && i > 0) { // Backspace
            i--; printf("\b \b");
        }
        else if (ch >= 32 && ch <= 126 && i < 29) {
            p[i++] = ch;
            printf("%c", show ? ch : '*');
        }
    }
    p[i] = '\0'; printf("\n");
#else
    fgets(p, 30, stdin);
    p[strcspn(p, "\n")] = '\0';
#endif
}

// =========================================================================
// 1. REGISTRATION & LOGIN
// =========================================================================
void registration() {
    if (supplierCount >= MAX_SUPPLIER) {
        printf(" [ERROR] Supplier Limit Full!\n");
        return;
    }

    printf("\n--- Supplier Registration ---\n");
    struct Supplier newS;
    
    printf(" Name: "); 
    scanf(" %29[^\n]", newS.name);
    printf(" Product you supply: "); 
    scanf(" %29[^\n]", newS.product);

    while (1) {
        printf(" Username (Email): "); 
        scanf("%49s", newS.email);

        if (validEmail(newS.email) == 0) {
            printf(" [ERROR] Invalid Email Format! (e.g., example@gmail.com)\n");
            continue;
        }

        int dup = 0;
        for (int i = 0; i < supplierCount; i++) {
            if (strcmp(s[i].email, newS.email) == 0) { dup = 1; break; }
        }
        if (dup) { printf(" [ERROR] Email already registered!\n"); continue; }
        break;
    }

    int show;
    printf(" Show Password? (1=Yes, 0=No): "); 
    scanf("%d", &show); clearInput();
    if (show != 1) show = 0;
    passwordInput(newS.pass, show);

    // Auto ID Generation
    int maxId = 200;
    for (int i = 0; i < supplierCount; i++) if (s[i].id > maxId) maxId = s[i].id;
    newS.id = maxId + 1;

    s[supplierCount++] = newS;
    printf("\n [SUCCESS] Registration Successful! Your ID is %d\n", newS.id);
    printf(" Please Login to continue.\n");
}

int login() {
    char email[50], pass[30];
    int show;

    printf("\n--- Supplier Login ---\n");
    printf(" Username (Email): "); scanf("%49s", email);

    if (validEmail(email) == 0) {
        printf(" [ERROR] Invalid Email Format!\n"); return 0;
    }

    printf(" Show Password? (1=Yes, 0=No): "); scanf("%d", &show); clearInput();
    if (show != 1) show = 0;
    passwordInput(pass, show);

    for (int i = 0; i < supplierCount; i++) {
        if (strcmp(email, s[i].email) == 0 && strcmp(pass, s[i].pass) == 0) {
            currentSupplierId = s[i].id;
            strcpy(currentSupplierName, s[i].name);
            printf("\n [SUCCESS] Welcome, %s!\n", s[i].name);
            return 1;
        }
    }
    printf("\n [ERROR] Login Failed! Wrong Email or Password.\n");
    return 0;
}

// =========================================================================
// DASHBOARD FUNCTIONS (10 Tasks)
// =========================================================================

// Task 1: My Profile (View, Edit)
void myProfile() {
    int ch;
    printf("\n--- 1. MY PROFILE ---\n");
    printf(" 1. View Profile\n 2. Edit Profile\n 3. Back\n");
    printf(" Enter Choice: "); scanf("%d", &ch); clearInput();

    if (ch == 1 || ch == 2) {
        for (int i = 0; i < supplierCount; i++) {
            if (s[i].id == currentSupplierId) {
                if (ch == 1) {
                    printf("\n ID: %d\n Name: %s\n Product: %s\n Email: %s\n", s[i].id, s[i].name, s[i].product, s[i].email);
                } else {
                    printf(" New Name (Old: %s): ", s[i].name); scanf(" %29[^\n]", s[i].name);
                    printf(" New Product (Old: %s): ", s[i].product); scanf(" %29[^\n]", s[i].product);
                    strcpy(currentSupplierName, s[i].name);
                    printf(" [SUCCESS] Profile Updated!\n");
                }
                break;
            }
        }
    }
}

// Task 2: Manage Products (Add, Edit, Delete, View)
void manageProducts() {
    int ch;
    do {
        printf("\n--- 2. MANAGE PRODUCTS ---\n");
        printf(" 1. View Products\n 2. Add Product\n 3. Edit Product\n 4. Delete Product\n 5. Back\n");
        printf(" Enter Choice: "); scanf("%d", &ch); clearInput();

        if (ch == 1) {
            printf("\n%-5s | %-20s | %-10s | %-10s\n", "ID", "Product Name", "Qty", "Price");
            for (int i = 0; i < productCount; i++)
                printf("%-5d | %-20s | %-10d | %.2f\n", products[i].id, products[i].name, products[i].qty, products[i].price);
        }
        else if (ch == 2) {
            printf(" Enter ID: "); scanf("%d", &products[productCount].id);
            printf(" Enter Name: "); scanf(" %29[^\n]", products[productCount].name);
            printf(" Enter Qty: "); scanf("%d", &products[productCount].qty);
            printf(" Enter Price: "); scanf("%f", &products[productCount].price); clearInput();
            productCount++;
            printf(" [SUCCESS] Product Added!\n");
        }
        else if (ch == 3) {
            int id; printf(" Enter Product ID to Edit: "); scanf("%d", &id); clearInput();
            for (int i = 0; i < productCount; i++) {
                if (products[i].id == id) {
                    printf(" New Name: "); scanf(" %29[^\n]", products[i].name);
                    printf(" New Qty: "); scanf("%d", &products[i].qty);
                    printf(" New Price: "); scanf("%f", &products[i].price); clearInput();
                    printf(" [SUCCESS] Product Updated!\n"); break;
                }
            }
        }
        else if (ch == 4) {
            int id; printf(" Enter Product ID to Delete: "); scanf("%d", &id); clearInput();
            for (int i = 0; i < productCount; i++) {
                if (products[i].id == id) {
                    for (int j = i; j < productCount - 1; j++) products[j] = products[j + 1];
                    productCount--;
                    printf(" [SUCCESS] Product Deleted!\n"); break;
                }
            }
        }
    } while (ch != 5);
}

// Task 3: Manage Supply Requests (Add, Edit, Delete, View)
void manageRequests() {
    int ch;
    do {
        printf("\n--- 3. SUPPLY REQUESTS ---\n");
        printf(" 1. View Requests\n 2. Add Request\n 3. Edit Request\n 4. Delete Request\n 5. Back\n");
        printf(" Enter Choice: "); scanf("%d", &ch); clearInput();

        if (ch == 1) {
            printf("\n%-8s | %-15s | %-10s | %-10s\n", "Req ID", "Product", "Qty", "Status");
            for (int i = 0; i < requestCount; i++) {
                if (requests[i].supplierId == currentSupplierId)
                    printf("%-8d | %-15s | %-10d | %s\n", requests[i].reqId, requests[i].productName, requests[i].qty, requests[i].status);
            }
        }
        else if (ch == 2) {
            int maxId = 500;
            for (int i = 0; i < requestCount; i++) if (requests[i].reqId > maxId) maxId = requests[i].reqId;
            requests[requestCount].reqId = maxId + 1;
            requests[requestCount].supplierId = currentSupplierId;
            printf(" Product Name: "); scanf(" %29[^\n]", requests[requestCount].productName);
            printf(" Quantity: "); scanf("%d", &requests[requestCount].qty); clearInput();
            strcpy(requests[requestCount].status, "Pending");
            requestCount++;
            printf(" [SUCCESS] Request Added!\n");
        }
        else if (ch == 3) {
            int id; printf(" Enter Request ID to Edit: "); scanf("%d", &id); clearInput();
            for (int i = 0; i < requestCount; i++) {
                if (requests[i].reqId == id && requests[i].supplierId == currentSupplierId) {
                    printf(" New Qty: "); scanf("%d", &requests[i].qty); clearInput();
                    printf(" New Status (Pending/Completed): "); scanf(" %19[^\n]", requests[i].status);
                    printf(" [SUCCESS] Request Updated!\n"); break;
                }
            }
        }
        else if (ch == 4) {
            int id; printf(" Enter Request ID to Delete: "); scanf("%d", &id); clearInput();
            for (int i = 0; i < requestCount; i++) {
                if (requests[i].reqId == id && requests[i].supplierId == currentSupplierId) {
                    for (int j = i; j < requestCount - 1; j++) requests[j] = requests[j + 1];
                    requestCount--;
                    printf(" [SUCCESS] Request Deleted!\n"); break;
                }
            }
        }
    } while (ch != 5);
}

// Task 4: View All System Products
void viewSystemProducts() {
    printf("\n--- 4. ALL SYSTEM PRODUCTS ---\n");
    for (int i = 0; i < productCount; i++) {
        printf(" ID: %d | %s | Qty: %d | Price: %.2f\n", products[i].id, products[i].name, products[i].qty, products[i].price);
    }
}

// Task 5: Supply History
void supplyHistory() {
    printf("\n--- 5. MY SUPPLY HISTORY ---\n");
    int found = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].supplierId == currentSupplierId) {
            printf(" Req #%d | %s | Qty: %d | %s\n", requests[i].reqId, requests[i].productName, requests[i].qty, requests[i].status);
            found = 1;
        }
    }
    if (!found) printf(" No history found.\n");
}

// Task 6: Check Pending Requests
void pendingRequests() {
    printf("\n--- 6. PENDING REQUESTS ---\n");
    for (int i = 0; i < requestCount; i++) {
        if (strcmp(requests[i].status, "Pending") == 0 && requests[i].supplierId == currentSupplierId) {
            printf(" Req #%d | %s | Qty: %d\n", requests[i].reqId, requests[i].productName, requests[i].qty);
        }
    }
}

// Task 7: View Supplier Directory
void supplierDirectory() {
    printf("\n--- 7. SUPPLIER DIRECTORY ---\n");
    for (int i = 0; i < supplierCount; i++) {
        printf(" ID: %d | Name: %s | Supplies: %s\n", s[i].id, s[i].name, s[i].product);
    }
}

// Task 8: Low Stock Alert
void lowStockAlert() {
    printf("\n--- 8. LOW STOCK ALERT ---\n");
    int alert = 0;
    for (int i = 0; i < productCount; i++) {
        if (products[i].qty < 20) {
            printf(" [!] %s is low on stock (Only %d left)\n", products[i].name, products[i].qty);
            alert = 1;
        }
    }
    if (!alert) printf(" All products have healthy stock.\n");
}

// Task 9: Change Password
void changePassword() {
    char oldPass[30], newPass[30];
    printf("\n--- 9. CHANGE PASSWORD ---\n");
    printf(" Enter Old Password: "); passwordInput(oldPass, 0);
    
    for (int i = 0; i < supplierCount; i++) {
        if (s[i].id == currentSupplierId) {
            if (strcmp(s[i].pass, oldPass) != 0) {
                printf(" [ERROR] Incorrect Old Password!\n"); return;
            }
            printf(" Enter New Password: "); passwordInput(newPass, 0);
            strcpy(s[i].pass, newPass);
            printf(" [SUCCESS] Password Changed Successfully!\n");
            return;
        }
    }
}

// Task 10: System Info
void systemInfo() {
    printf("\n--- 10. SYSTEM INFORMATION ---\n");
    printf(" Total Registered Suppliers: %d\n", supplierCount);
    printf(" Total Products in System: %d\n", productCount);
    printf(" Total Supply Requests: %d\n", requestCount);
    printf(" Logged in as: %s (ID: %d)\n", currentSupplierName, currentSupplierId);
}

// =========================================================================
// DASHBOARD MENU
// =========================================================================
void dashboard() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("                SUPPLIER DASHBOARD                       \n");
        printf("                Welcome, %-15s                \n", currentSupplierName);
        printf("=========================================================\n");
        printf(" 1.  My Profile (View/Edit)\n");
        printf(" 2.  Manage Products (Add/Edit/Delete)\n");
        printf(" 3.  Manage Supply Requests (Add/Edit/Delete)\n");
        printf(" 4.  View All System Products\n");
        printf(" 5.  My Supply History\n");
        printf(" 6.  Check Pending Requests\n");
        printf(" 7.  Supplier Directory\n");
        printf(" 8.  Low Stock Alert\n");
        printf(" 9.  Change Password\n");
        printf(" 10. System Info\n");
        printf(" 11. Logout\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: "); 
        
        if (scanf("%d", &ch) != 1) { clearInput(); printf(" [ERROR] Invalid Input!\n"); continue; }
        clearInput();

        switch (ch) {
            case 1: myProfile(); break;
            case 2: manageProducts(); break;
            case 3: manageRequests(); break;
            case 4: viewSystemProducts(); break;
            case 5: supplyHistory(); break;
            case 6: pendingRequests(); break;
            case 7: supplierDirectory(); break;
            case 8: lowStockAlert(); break;
            case 9: changePassword(); break;
            case 10: systemInfo(); break;
            case 11: printf("\n [SYSTEM] Logging out...\n"); break;
            default: printf(" [ERROR] Invalid Choice!\n");
        }
    } while (ch != 11);
}

// =========================================================================
// MAIN FUNCTION
// =========================================================================
int main() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("               SUPPLIER MANAGEMENT SYSTEM                \n");
        printf("=========================================================\n");
        printf(" 1. Register (New Supplier)\n");
        printf(" 2. Login\n");
        printf(" 3. Exit\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: ");
        
        if (scanf("%d", &ch) != 1) { clearInput(); continue; }
        clearInput();

        if (ch == 1) {
            registration();
        } 
        else if (ch == 2) {
            if (login()) {
                dashboard();
            }
        } 
        else if (ch == 3) {
            printf(" Thank You! Exiting...\n");
        } 
        else {
            printf(" [ERROR] Invalid Choice!\n");
        }

    } while (ch != 3);

    return 0;
}