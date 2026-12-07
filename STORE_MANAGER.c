
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#endif

// =========================================================================
// CONSTANTS
// =========================================================================
#define MAX_PRODUCTS 200
#define MAX_SUPPLIERS 100
#define MAX_CUSTOMERS 100
#define MAX_ORDERS 500
#define MAX_MANAGERS 10
#define MAX_TRANSACTIONS 1000

// =========================================================================
// STRUCTURES
// =========================================================================
struct Product { int id; char name[50]; int quantity; float price; float cost; };
struct Supplier { int id; char name[50]; char product[50]; };
struct Customer { int id; char name[50]; char phone[20]; float dueAmount; };
struct Order { int id; char customer[50]; int productId; int qty; float totalAmount; float paidAmount; };
struct StoreManager { char name[50]; char email[50]; char phone[20]; char password[30]; };
struct Transaction { int transId; char type[20]; char description[100]; float amount; };

// =========================================================================
// GLOBAL DATA (Shuru te kisu data deya ache test korar jonno)
// =========================================================================
struct Product products[MAX_PRODUCTS] = {
    {1, "Gaming Keyboard", 20, 1500, 1200}, {2, "Wireless Mouse", 30, 800, 600}
};
int productCount = 2;

struct Supplier suppliers[MAX_SUPPLIERS] = {
    {201, "KABIR ENTERPRISE", "Keyboard"}
};
int supplierCount = 1;

struct Customer customers[MAX_CUSTOMERS] = {
    {101, "Alvi Meraj", "", 0}, {102, "Munna", "", 500},
    {103, "Tawky", "", 0}, {104, "Nurnobee", "", 0}
};
int customerCount = 4;

struct Order orders[MAX_ORDERS];
int orderCount = 0;

struct Transaction transactions[MAX_TRANSACTIONS];
int transCount = 0;

struct StoreManager managers[MAX_MANAGERS];
int managerCount = 0; // Shuru te kono manager nei

struct StoreManager currentManager; // Login kora manager store korbe

// =========================================================================
// UTILITY FUNCTIONS
// =========================================================================
void clearInput() { int ch; while ((ch = getchar()) != '\n' && ch != EOF); }
void readLine(char text[], int size) { if (fgets(text, size, stdin) != NULL) { text[strcspn(text, "\n")] = '\0'; } }

int validEmail(char email[]) {
    int at = -1, dot = -1;
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == ' ') return 0;
        if (email[i] == '@') { if (at != -1) return 0; at = i; }
        if (email[i] == '.' && at != -1) dot = i;
    }
    if (at <= 0 || dot <= at + 1 || email[dot + 1] == '\0') return 0;
    return 1;
}

void readPassword(char password[], int size) {
    int i = 0, ch;
    printf(" Password: ");
#ifdef _WIN32
    while (1) {
        ch = _getch();
        if (ch == 13) break; // Enter
        if (ch == 8) { if (i > 0) { i--; printf("\b \b"); } } // Backspace
        else if (ch >= 32 && ch <= 126 && i < size - 1) {
            password[i++] = (char)ch;
            printf("*");
        }
    }
    password[i] = '\0'; printf("\n");
#else
    readLine(password, size);
#endif
}

void saveAllFiles() {
    FILE *fp = fopen("store_managers.txt", "w");
    if(fp) {
        for(int i=0; i<managerCount; i++) {
            fprintf(fp, "%s,%s,%s,%s\n", managers[i].name, managers[i].email, managers[i].phone, managers[i].password);
        }
        fclose(fp);
    }
}

// =========================================================================
// 1. REGISTRATION (PROGRAM ER SHURU)
// =========================================================================
void registerManager() {
    printf("\n=========================================================\n");
    printf("             STORE MANAGER REGISTRATION                  \n");
    printf("=========================================================\n");
    
    struct StoreManager m;
    printf(" Enter Name: "); readLine(m.name, 50);
    
    while(1) {
        printf(" Enter Email: "); readLine(m.email, 50);
        if(!validEmail(m.email)) { printf(" [ERROR] Invalid Email format!\n"); continue; }
        break;
    }
    
    printf(" Enter Phone: "); readLine(m.phone, 20);
    readPassword(m.password, 30);
    
    managers[managerCount++] = m;
    saveAllFiles();
    printf("\n [SUCCESS] Registration Successful! Please Login to continue.\n");
}

// =========================================================================
// 2. LOGIN
// =========================================================================
int loginManager() {
    char email[50], pass[30];
    printf("\n=========================================================\n");
    printf("                STORE MANAGER LOGIN                      \n");
    printf("=========================================================\n");
    
    printf(" Email: "); readLine(email, 50);
    readPassword(pass, 30);
    
    for(int i=0; i<managerCount; i++) {
        if(strcmp(managers[i].email, email) == 0 && strcmp(managers[i].password, pass) == 0) {
            currentManager = managers[i];
            printf("\n [SUCCESS] Welcome, %s!\n", currentManager.name);
            return 1;
        }
    }
    
    printf("\n [ERROR] Invalid Email or Password!\n");
    return 0;
}

// =========================================================================
// MANAGER DASHBOARD TASKS (Add, Edit, Delete)
// =========================================================================

// TASK 1: Manage Products
void manageProducts() {
    int ch, id;
    do {
        printf("\n--- MANAGE PRODUCTS ---\n");
        printf(" 1. View Products\n 2. Add Product\n 3. Edit Product\n 4. Delete Product\n 5. Back\n");
        printf(" Enter Choice: "); scanf("%d", &ch); clearInput();
        
        if(ch == 1) {
            printf("\n%-5s | %-20s | %-10s | %-10s\n", "ID", "Name", "Stock", "Price");
            for(int i=0; i<productCount; i++) printf("%-5d | %-20s | %-10d | %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
        }
        else if(ch == 2) {
            printf(" ID: "); scanf("%d", &products[productCount].id); clearInput();
            printf(" Name: "); readLine(products[productCount].name, 50);
            printf(" Qty: "); scanf("%d", &products[productCount].quantity);
            printf(" Price: "); scanf("%f", &products[productCount].price); clearInput();
            products[productCount].cost = products[productCount].price * 0.8; // Auto cost
            productCount++; printf(" [SUCCESS] Added!\n");
        }
        else if(ch == 3) {
            printf(" ID to Edit: "); scanf("%d", &id); clearInput();
            for(int i=0; i<productCount; i++) if(products[i].id == id) {
                printf(" New Name: "); readLine(products[i].name, 50);
                printf(" New Price: "); scanf("%f", &products[i].price); clearInput();
                printf(" [SUCCESS] Updated!\n"); break;
            }
        }
        else if(ch == 4) {
            printf(" ID to Delete: "); scanf("%d", &id); clearInput();
            for(int i=0; i<productCount; i++) if(products[i].id == id) {
                for(int j=i; j<productCount-1; j++) products[j]=products[j+1];
                productCount--; printf(" [SUCCESS] Deleted!\n"); break;
            }
        }
    } while(ch != 5);
}

// TASK 2: Manage Suppliers
void manageSuppliers() {
    int ch, id;
    do {
        printf("\n--- MANAGE SUPPLIERS ---\n");
        printf(" 1. View\n 2. Add\n 3. Edit\n 4. Delete\n 5. Back\n");
        printf(" Enter Choice: "); scanf("%d", &ch); clearInput();
        
        if(ch == 1) {
            for(int i=0; i<supplierCount; i++) printf("%d | %s | %s\n", suppliers[i].id, suppliers[i].name, suppliers[i].product);
        }
        else if(ch == 2) {
            printf(" ID: "); scanf("%d", &suppliers[supplierCount].id); clearInput();
            printf(" Name: "); readLine(suppliers[supplierCount].name, 50);
            printf(" Product: "); readLine(suppliers[supplierCount].product, 50);
            supplierCount++; printf(" [SUCCESS] Added!\n");
        }
        else if(ch == 3) {
            printf(" ID: "); scanf("%d", &id); clearInput();
            for(int i=0; i<supplierCount; i++) if(suppliers[i].id == id) {
                printf(" New Name: "); readLine(suppliers[i].name, 50);
                printf(" [SUCCESS] Updated!\n"); break;
            }
        }
        else if(ch == 4) {
            printf(" ID: "); scanf("%d", &id); clearInput();
            for(int i=0; i<supplierCount; i++) if(suppliers[i].id == id) {
                for(int j=i; j<supplierCount-1; j++) suppliers[j]=suppliers[j+1];
                supplierCount--; printf(" [SUCCESS] Deleted!\n"); break;
            }
        }
    } while(ch != 5);
}

// TASK 3: Manage Customers
void manageCustomers() {
    int ch, id;
    do {
        printf("\n--- MANAGE CUSTOMERS ---\n");
        printf(" 1. View\n 2. Add\n 3. Edit\n 4. Delete\n 5. Back\n");
        printf(" Enter Choice: "); scanf("%d", &ch); clearInput();
        
        if(ch == 1) {
            for(int i=0; i<customerCount; i++) printf("%d | %s | Due: %.2f\n", customers[i].id, customers[i].name, customers[i].dueAmount);
        }
        else if(ch == 2) {
            printf(" ID: "); scanf("%d", &customers[customerCount].id); clearInput();
            printf(" Name: "); readLine(customers[customerCount].name, 50);
            printf(" Phone: "); readLine(customers[customerCount].phone, 20);
            customers[customerCount].dueAmount = 0;
            customerCount++; printf(" [SUCCESS] Added!\n");
        }
        else if(ch == 3) {
            printf(" ID: "); scanf("%d", &id); clearInput();
            for(int i=0; i<customerCount; i++) if(customers[i].id == id) {
                printf(" New Name: "); readLine(customers[i].name, 50);
                printf(" [SUCCESS] Updated!\n"); break;
            }
        }
        else if(ch == 4) {
            printf(" ID: "); scanf("%d", &id); clearInput();
            for(int i=0; i<customerCount; i++) if(customers[i].id == id) {
                for(int j=i; j<customerCount-1; j++) customers[j]=customers[j+1];
                customerCount--; printf(" [SUCCESS] Deleted!\n"); break;
            }
        }
    } while(ch != 5);
}

// TASK 4: Restock Product
void restockProduct() {
    int id, qty;
    printf("\n--- RESTOCK PRODUCT ---\n");
    printf(" Enter Product ID: "); scanf("%d", &id); clearInput();
    for(int i=0; i<productCount; i++) {
        if(products[i].id == id) {
            printf(" Current Stock: %d\n Add Qty: ", products[i].quantity); scanf("%d", &qty); clearInput();
            if(qty > 0) { products[i].quantity += qty; printf(" [SUCCESS] New Stock: %d\n", products[i].quantity); }
            return;
        }
    }
    printf(" [ERROR] Product not found.\n");
}

// TASK 5: Process Order
void processOrder() {
    struct Order o;
    printf("\n--- PROCESS NEW ORDER ---\n");
    printf(" Order ID: "); scanf("%d", &o.id); clearInput();
    printf(" Customer Name: "); readLine(o.customer, 50);
    printf(" Product ID: "); scanf("%d", &o.productId);
    
    int pIdx = -1;
    for(int i=0; i<productCount; i++) if(products[i].id == o.productId) pIdx = i;
    if(pIdx == -1) { printf(" [ERROR] Invalid Product ID!\n"); return; }
    
    printf(" Quantity: "); scanf("%d", &o.qty); clearInput();
    if(o.qty > products[pIdx].quantity) { printf(" [ERROR] Not enough stock!\n"); return; }
    
    o.totalAmount = o.qty * products[pIdx].price;
    printf(" Total Bill: %.2f\n Paid Amount: ", o.totalAmount); scanf("%f", &o.paidAmount); clearInput();
    
    if(o.paidAmount > o.totalAmount) o.paidAmount = o.totalAmount;
    products[pIdx].quantity -= o.qty;
    orders[orderCount++] = o;
    
    float due = o.totalAmount - o.paidAmount;
    if(due > 0) {
        for(int i=0; i<customerCount; i++) if(strcmp(customers[i].name, o.customer) == 0) customers[i].dueAmount += due;
    }
    printf(" [SUCCESS] Order Processed! Due: %.2f\n", due);
}

// TASK 6: View Orders
void viewOrders() {
    printf("\n--- ALL ORDERS ---\n");
    for(int i=0; i<orderCount; i++) printf("Order %d | %s | Total: %.2f\n", orders[i].id, orders[i].customer, orders[i].totalAmount);
}

// TASK 7: Collect Due Payment
void collectPayment() {
    int id; float amt;
    printf("\n--- COLLECT PAYMENT ---\n");
    printf(" Customer ID: "); scanf("%d", &id); clearInput();
    for(int i=0; i<customerCount; i++) {
        if(customers[i].id == id) {
            printf(" Due: %.2f\n Pay Amount: ", customers[i].dueAmount); scanf("%f", &amt); clearInput();
            if(amt > 0 && amt <= customers[i].dueAmount) {
                customers[i].dueAmount -= amt;
                printf(" [SUCCESS] Remaining Due: %.2f\n", customers[i].dueAmount);
            } else printf(" [ERROR] Invalid amount.\n");
            return;
        }
    }
}

// TASK 8: Transaction History
void viewTransactions() {
    printf("\n--- TRANSACTION HISTORY ---\n");
    for(int i=0; i<transCount; i++) printf("%d | %s | %.2f\n", transactions[i].transId, transactions[i].type, transactions[i].amount);
}

// TASK 9: Stock Report
void stockReport() {
    printf("\n--- STOCK REPORT ---\n");
    for(int i=0; i<productCount; i++) {
        printf("%-20s | Stock: %d\n", products[i].name, products[i].quantity);
        if(products[i].quantity < 5) printf("   [!] LOW STOCK ALERT!\n");
    }
}

// TASK 10: View Profile
void viewProfile() {
    printf("\n--- MY PROFILE ---\n");
    printf(" Name: %s\n Email: %s\n Phone: %s\n", currentManager.name, currentManager.email, currentManager.phone);
}

// =========================================================================
// DASHBOARD
// =========================================================================
void managerDashboard() {
    int choice;
    do {
        printf("\n=========================================================\n");
        printf("              STORE MANAGER DASHBOARD                    \n");
        printf("                Logged in as: %-15s           \n", currentManager.name);
        printf("=========================================================\n");
        printf(" 1.  Manage Products (Add/Edit/Delete)\n");
        printf(" 2.  Manage Suppliers (Add/Edit/Delete)\n");
        printf(" 3.  Manage Customers (Add/Edit/Delete)\n");
        printf(" 4.  Restock Product\n");
        printf(" 5.  Process New Order\n");
        printf(" 6.  View All Orders\n");
        printf(" 7.  Collect Due Payment\n");
        printf(" 8.  View Transaction History\n");
        printf(" 9.  Generate Stock Report\n");
        printf(" 10. View My Profile\n");
        printf(" 11. Logout\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: ");
        
        if (scanf("%d", &choice) != 1) { clearInput(); printf(" [ERROR] Invalid Input.\n"); continue; }
        clearInput();
        
        switch (choice) {
            case 1: manageProducts(); break;
            case 2: manageSuppliers(); break;
            case 3: manageCustomers(); break;
            case 4: restockProduct(); break;
            case 5: processOrder(); break;
            case 6: viewOrders(); break;
            case 7: collectPayment(); break;
            case 8: viewTransactions(); break;
            case 9: stockReport(); break;
            case 10: viewProfile(); break;
            case 11: printf("\n [SYSTEM] Logging out...\n"); break;
            default: printf(" [ERROR] Invalid Choice!\n");
        }
    } while (choice != 11);
}

// =========================================================================
// MAIN FUNCTION
// =========================================================================
int main() {
    // Step 1: Registration
    printf("=========================================================\n");
    printf("          WELCOME TO STORE MANAGER PORTAL                \n");
    printf("=========================================================\n");
    printf(" You need to register first to use the system.\n");
    
    registerManager();

    // Step 2: Login
    while(1) {
        if(loginManager()) {
            // Step 3: Dashboard
            managerDashboard();
            break; // Logout hole break hobe
        }
    }

    return 0;
}