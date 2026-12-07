#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#endif

// =========================================================================
// CONSTANTS & DEFINITIONS
// =========================================================================
#define MAX_CUSTOMERS 100
#define MAX_SUPPLIERS 100
#define MAX_MANAGERS 100
#define MAX_SALES 100
#define MAX_PRODUCTS 200
#define MAX_ORDERS 500
#define MAX_TRANSACTIONS 1000

// =========================================================================
// STRUCTURES
// =========================================================================
struct Customer { int id; char name[50]; char phone[20]; float dueAmount; };
struct Supplier { int id; char name[50]; char product[50]; };
struct StoreManager { int id; char name[50]; char phone[20]; };
struct SalesStaff { int id; char name[50]; char phone[20]; };
struct Product { int id; char name[50]; int quantity; float price; float cost; };
struct Order { int id; char customer[50]; int productId; int qty; float totalAmount; float paidAmount; };

struct Transaction {
    int transId;
    char type[20]; 
    int refId;     
    char description[100];
    float amount;
};

struct AdminProfile {
    char name[50];
    char email[50];
    char password[30];
    char phone[20];
} admin = {"Super Admin", "", "", ""};

// =========================================================================
// GLOBAL DATA STORES
// =========================================================================
struct Customer customers[MAX_CUSTOMERS] = {
    {101, "Alvi Meraj", "", 0}, {102, "Munna", "", 500},
    {103, "Tawky", "", 0}, {104, "Nurnobee", "", 0}
};
int customerCount = 4;

struct Supplier suppliers[MAX_SUPPLIERS] = {
    {201, "KABIR ENTERPRISE", "Keyboard"}, {202, "SADIK TRADERS", "Mouse"}, {203, "JAHED BROTHERS", "Printer"}
};
int supplierCount = 3;

struct StoreManager managers[MAX_MANAGERS] = {
    {301, "Sakib", ""}, {302, "Rafi", ""}, {303, "Nuhas", ""}
};
int managerCount = 3;

struct SalesStaff salesStaff[MAX_SALES] = {
    {401, "Nayeem", ""}, {402, "Kamal", ""}, {403, "Anis", ""}
};
int salesCount = 3;

struct Product products[MAX_PRODUCTS] = {
    {1, "Gaming Keyboard", 20, 1500, 1200}, {2, "Wireless Mouse", 30, 800, 600}, {3, "24-inch Monitor", 10, 12000, 10000}
};
int productCount = 3;

struct Order orders[MAX_ORDERS] = {
    {501, "Customer 1", 1, 2, 3000, 3000}, {502, "Customer 2", 2, 5, 4000, 3500},
    {503, "Customer 3", 3, 1, 12000, 12000}
};
int orderCount = 3;

struct Transaction transactions[MAX_TRANSACTIONS];
int transCount = 0;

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
    if (at <= 0 || dot <= at + 1 || email[dot + 1] == '\0' || email[at + 1] == '.' || email[at - 1] == '.') return 0;
    return 1;
}

void readPassword(char password[], int size, int show) {
    int i = 0, ch;
    printf(" Password: ");
#ifdef _WIN32
    while (1) {
        ch = _getch();
        if (ch == 13) break;
        if (ch == 8) { if (i > 0) { i--; printf("\b \b"); } }
        else if (ch >= 32 && ch <= 126 && i < size - 1) {
            password[i++] = (char)ch;
            printf(show == 1 ? "%c" : "*");
        }
    }
    password[i] = '\0'; printf("\n");
#else
    readLine(password, size);
#endif
}

void addTransaction(const char* type, int refId, const char* desc, float amount) {
    if(transCount < MAX_TRANSACTIONS) {
        transactions[transCount].transId = 1000 + transCount;
        strcpy(transactions[transCount].type, type);
        transactions[transCount].refId = refId;
        strcpy(transactions[transCount].description, desc);
        transactions[transCount].amount = amount;
        transCount++;
    }
}

// =========================================================================
// FILE SAVING MODULE (LIVE CSV UPDATE)
// =========================================================================
void saveAllCSVFiles() {
    FILE *fp;
    
    fp = fopen("customers.csv", "w"); 
    if (fp) { fprintf(fp, "ID,Name,Phone,DueAmount\n"); for (int i=0;i<customerCount;i++) fprintf(fp, "%d,%s,%s,%.2f\n", customers[i].id, customers[i].name, customers[i].phone, customers[i].dueAmount); fclose(fp); }
    
    fp = fopen("suppliers.csv", "w"); 
    if (fp) { fprintf(fp, "ID,Name,Product\n"); for (int i=0;i<supplierCount;i++) fprintf(fp, "%d,%s,%s\n", suppliers[i].id, suppliers[i].name, suppliers[i].product); fclose(fp); }
    
    fp = fopen("store_managers.csv", "w"); 
    if (fp) { fprintf(fp, "ID,Name,Phone\n"); for (int i=0;i<managerCount;i++) fprintf(fp, "%d,%s,%s\n", managers[i].id, managers[i].name, managers[i].phone); fclose(fp); }
    
    fp = fopen("sales_staff.csv", "w"); 
    if (fp) { fprintf(fp, "ID,Name,Phone\n"); for (int i=0;i<salesCount;i++) fprintf(fp, "%d,%s,%s\n", salesStaff[i].id, salesStaff[i].name, salesStaff[i].phone); fclose(fp); }
    
    fp = fopen("products.csv", "w"); 
    if (fp) { fprintf(fp, "ID,Name,Quantity,Price,Cost\n"); for (int i=0;i<productCount;i++) fprintf(fp, "%d,%s,%d,%.2f,%.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price, products[i].cost); fclose(fp); }
    
    fp = fopen("orders.csv", "w"); 
    if (fp) { fprintf(fp, "OrderID,Customer,ProductID,Qty,TotalAmount,PaidAmount\n"); for (int i=0;i<orderCount;i++) fprintf(fp, "%d,%s,%d,%d,%.2f,%.2f\n", orders[i].id, orders[i].customer, orders[i].productId, orders[i].qty, orders[i].totalAmount, orders[i].paidAmount); fclose(fp); }
    
    fp = fopen("transactions.csv", "w"); 
    if (fp) { fprintf(fp, "TransID,Type,RefID,Description,Amount\n"); for (int i=0;i<transCount;i++) fprintf(fp, "%d,%s,%d,%s,%.2f\n", transactions[i].transId, transactions[i].type, transactions[i].refId, transactions[i].description, transactions[i].amount); fclose(fp); }
    
    fp = fopen("admin_profile.csv", "w"); 
    if (fp) { fprintf(fp, "Name,Email,Phone,Password\n"); fprintf(fp, "%s,%s,%s,%s\n", admin.name, admin.email, admin.phone, admin.password); fclose(fp); }
    
    fp = fopen("stock_report.csv", "w"); 
    if (fp) { fprintf(fp, "Product ID,Name,Stock,Price,Cost,StockValue\n"); for (int i=0;i<productCount;i++) fprintf(fp, "%d,%s,%d,%.2f,%.2f,%.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price, products[i].cost, (products[i].quantity * products[i].cost)); fclose(fp); }
    
    printf("\n  [SYSTEM] All CSV files updated successfully on disk.\n");
}

// =========================================================================
// LOGIN MODULE
// =========================================================================
void login() {
    char username[50], password[30];
    int show;
    if (admin.password[0] == '\0') {
        printf("\n [ERROR] Admin password is not configured. Set it in the local admin initializer before compiling.\n");
        return;
    }
    printf("\n=========================================================\n");
    printf("          STOCK & INVENTORY MANAGEMENT SYSTEM            \n");
    printf("                ADMIN SECURE LOGIN                       \n");
    printf("=========================================================\n");
    while (1) {
        printf(" Username (Email): ");
        readLine(username, sizeof(username));
        if (validEmail(username) == 0) { printf(" [ERROR] Invalid Email Format! (e.g., admin@gmail.com)\n\n"); continue; }
        
        printf(" Show Password? (1=Yes, 0=No): ");
        if (scanf("%d", &show) != 1) { clearInput(); printf(" [ERROR] Invalid Input.\n\n"); continue; }
        clearInput();
        
        readPassword(password, sizeof(password), show);
        if (strcmp(password, admin.password) == 0) { 
            printf("\n [SUCCESS] Access Granted. Welcome, %s!\n", admin.name); 
            strcpy(admin.email, username);
            break; 
        }
        printf("\n [ERROR] Incorrect Password! Try Again.\n\n");
    }
}

// =========================================================================
// FEATURE 1: CUSTOMER DUE MANAGEMENT
// =========================================================================
void manageCustomerDues() {
    int ch, id;
    do {
        printf("\n=========================================================\n");
        printf("             CUSTOMER DUE MANAGEMENT                     \n");
        printf("=========================================================\n");
        printf(" 1. View All Customers & Dues\n 2. Collect Payment\n 3. Add Manual Due\n 4. Back\n");
        printf(" Enter choice: "); scanf("%d", &ch); clearInput();
        
        switch(ch) {
            case 1:
                printf("\n---------------------------------------------------------\n");
                printf("| %-10s | %-20s | %-15s | %-12s |\n", "ID", "Customer Name", "Phone", "Due (BDT)");
                printf("---------------------------------------------------------\n");
                for (int i = 0; i < customerCount; i++) printf("| %-10d | %-20s | %-15s | %-12.2f |\n", customers[i].id, customers[i].name, customers[i].phone, customers[i].dueAmount);
                printf("---------------------------------------------------------\n");
                break;
            case 2: {
                float amt; printf(" Enter Customer ID: "); scanf("%d", &id); clearInput();
                for(int i=0; i<customerCount; i++) if(customers[i].id == id) {
                    printf(" Current Due: %.2f\n Enter Payment Amount: ", customers[i].dueAmount); scanf("%f", &amt); clearInput();
                    if(amt > 0 && amt <= customers[i].dueAmount) {
                        customers[i].dueAmount -= amt;
                        char desc[100]; sprintf(desc, "Payment collected from %s", customers[i].name);
                        addTransaction("PAYMENT", customers[i].id, desc, amt);
                        saveAllCSVFiles(); printf(" [SUCCESS] Payment Collected! New Due: %.2f\n", customers[i].dueAmount);
                    } else printf(" [ERROR] Invalid payment amount.\n");
                    return;
                } printf(" [ERROR] Customer not found.\n"); break;
            }
            case 3: {
                float amt; printf(" Enter Customer ID: "); scanf("%d", &id); clearInput();
                for(int i=0; i<customerCount; i++) if(customers[i].id == id) {
                    printf(" Enter Amount to Add to Due: "); scanf("%f", &amt); clearInput();
                    if(amt > 0) { customers[i].dueAmount += amt; saveAllCSVFiles(); printf(" [SUCCESS] Due Added! New Due: %.2f\n", customers[i].dueAmount); }
                    return;
                } printf(" [ERROR] Customer not found.\n"); break;
            }
        }
    } while(ch != 4);
}

// =========================================================================
// FEATURE 2: SYSTEM SETTINGS / ADMIN PROFILE
// =========================================================================
void manageAdminProfile() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("             SYSTEM SETTINGS & ADMIN PROFILE             \n");
        printf("=========================================================\n");
        printf(" 1. View Profile\n 2. Update Profile Info\n 3. Change Password\n 4. Back\n");
        printf(" Enter choice: "); scanf("%d", &ch); clearInput();
        
        switch(ch) {
            case 1:
                printf("\n--- ADMIN PROFILE ---\n");
                printf(" Name  : %s\n", admin.name);
                printf(" Email : %s\n", admin.email);
                printf(" Phone : %s\n", admin.phone);
                printf(" Pass  : ******\n");
                break;
            case 2:
                printf(" New Name (Old: %s): ", admin.name); readLine(admin.name, 50);
                printf(" New Phone (Old: %s): ", admin.phone); readLine(admin.phone, 20);
                saveAllCSVFiles(); printf(" [SUCCESS] Profile Updated!\n"); break;
            case 3: {
                char oldPass[30], newPass[30];
                printf(" Enter Old Password: "); readPassword(oldPass, 30, 0);
                if(strcmp(oldPass, admin.password) != 0) { printf(" [ERROR] Incorrect old password.\n"); break; }
                printf(" Enter New Password: "); readPassword(newPass, 30, 0);
                strcpy(admin.password, newPass);
                saveAllCSVFiles(); printf(" [SUCCESS] Password Changed!\n"); break;
            }
        }
    } while(ch != 4);
}

// =========================================================================
// CUSTOMER MANAGEMENT
// =========================================================================
void viewCustomers() {
    printf("\n---------------------------------------------------------\n");
    printf("| %-10s | %-20s | %-15s |\n", "ID", "Customer Name", "Phone");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < customerCount; i++) printf("| %-10d | %-20s | %-15s |\n", customers[i].id, customers[i].name, customers[i].phone);
    printf("---------------------------------------------------------\n");
}

void customerMenu() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("               CUSTOMER MANAGEMENT MENU                  \n");
        printf("=========================================================\n");
        printf(" 1. View All Customers\n 2. Add New Customer\n 3. Edit Customer Info\n 4. Delete Customer\n 5. Back to Main Menu\n");
        printf(" Enter choice: "); scanf("%d", &ch); clearInput();
        
        switch(ch) {
            case 1: viewCustomers(); break;
            case 2: 
                printf(" ID: "); scanf("%d", &customers[customerCount].id); clearInput();
                printf(" Name: "); readLine(customers[customerCount].name, 50);
                printf(" Phone: "); readLine(customers[customerCount].phone, 20);
                customers[customerCount].dueAmount = 0;
                customerCount++; saveAllCSVFiles(); printf(" [SUCCESS] Customer Added!\n"); break;
            case 3: {
                int id; printf(" Enter Customer ID to Edit: "); scanf("%d", &id); clearInput();
                for(int i=0; i<customerCount; i++) if(customers[i].id == id) {
                    printf(" New Name (Old: %s): ", customers[i].name); readLine(customers[i].name, 50);
                    printf(" New Phone (Old: %s): ", customers[i].phone); readLine(customers[i].phone, 20);
                    saveAllCSVFiles(); printf(" [SUCCESS] Customer Updated!\n"); return;
                } printf(" [ERROR] ID not found.\n"); break;
            }
            case 4: {
                int id; printf(" Enter Customer ID to Delete: "); scanf("%d", &id); clearInput();
                for(int i=0; i<customerCount; i++) if(customers[i].id == id) {
                    for(int j=i; j<customerCount-1; j++) customers[j] = customers[j+1];
                    customerCount--; saveAllCSVFiles(); printf(" [SUCCESS] Customer Deleted!\n"); return;
                } printf(" [ERROR] ID not found.\n"); break;
            }
        }
    } while(ch != 5);
}

// =========================================================================
// SUPPLIER MANAGEMENT
// =========================================================================
void viewSuppliers() {
    printf("\n---------------------------------------------------------\n");
    printf("| %-10s | %-20s | %-15s |\n", "ID", "Company Name", "Supplied Item");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < supplierCount; i++) printf("| %-10d | %-20s | %-15s |\n", suppliers[i].id, suppliers[i].name, suppliers[i].product);
    printf("---------------------------------------------------------\n");
}

void supplierMenu() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("               SUPPLIER MANAGEMENT MENU                  \n");
        printf("=========================================================\n");
        printf(" 1. View All Suppliers\n 2. Add New Supplier\n 3. Edit Supplier Info\n 4. Delete Supplier\n 5. Back to Main Menu\n");
        printf(" Enter choice: "); scanf("%d", &ch); clearInput();
        
        switch(ch) {
            case 1: viewSuppliers(); break;
            case 2: 
                printf(" ID: "); scanf("%d", &suppliers[supplierCount].id); clearInput();
                printf(" Company Name: "); readLine(suppliers[supplierCount].name, 50);
                printf(" Supplied Product: "); readLine(suppliers[supplierCount].product, 50);
                supplierCount++; saveAllCSVFiles(); printf(" [SUCCESS] Supplier Added!\n"); break;
            case 3: {
                int id; printf(" Enter Supplier ID to Edit: "); scanf("%d", &id); clearInput();
                for(int i=0; i<supplierCount; i++) if(suppliers[i].id == id) {
                    printf(" New Company Name (Old: %s): ", suppliers[i].name); readLine(suppliers[i].name, 50);
                    printf(" New Product (Old: %s): ", suppliers[i].product); readLine(suppliers[i].product, 50);
                    saveAllCSVFiles(); printf(" [SUCCESS] Supplier Updated!\n"); return;
                } printf(" [ERROR] ID not found.\n"); break;
            }
            case 4: {
                int id; printf(" Enter Supplier ID to Delete: "); scanf("%d", &id); clearInput();
                for(int i=0; i<supplierCount; i++) if(suppliers[i].id == id) {
                    for(int j=i; j<supplierCount-1; j++) suppliers[j] = suppliers[j+1];
                    supplierCount--; saveAllCSVFiles(); printf(" [SUCCESS] Supplier Deleted!\n"); return;
                } printf(" [ERROR] ID not found.\n"); break;
            }
        }
    } while(ch != 5);
}

// =========================================================================
// STAFF MANAGEMENT
// =========================================================================
void staffMenu() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("               STAFF MANAGEMENT MENU                     \n");
        printf("=========================================================\n");
        printf(" 1. View All Staff\n 2. Add Store Manager\n 3. Add Sales Staff\n 4. Edit Staff\n 5. Delete Staff\n 6. Back\n");
        printf(" Enter choice: "); scanf("%d", &ch); clearInput();
        
        switch(ch) {
            case 1:
                printf("\n--- MANAGERS ---\n");
                for(int i=0; i<managerCount; i++) printf("ID: %d | Name: %s | Phone: %s\n", managers[i].id, managers[i].name, managers[i].phone);
                printf("\n--- SALES STAFF ---\n");
                for(int i=0; i<salesCount; i++) printf("ID: %d | Name: %s | Phone: %s\n", salesStaff[i].id, salesStaff[i].name, salesStaff[i].phone);
                break;
            case 2:
                printf(" Manager ID: "); scanf("%d", &managers[managerCount].id); clearInput();
                printf(" Name: "); readLine(managers[managerCount].name, 50);
                printf(" Phone: "); readLine(managers[managerCount].phone, 20);
                managerCount++; saveAllCSVFiles(); printf(" [SUCCESS] Manager Added!\n"); break;
            case 3:
                printf(" Sales Staff ID: "); scanf("%d", &salesStaff[salesCount].id); clearInput();
                printf(" Name: "); readLine(salesStaff[salesCount].name, 50);
                printf(" Phone: "); readLine(salesStaff[salesCount].phone, 20);
                salesCount++; saveAllCSVFiles(); printf(" [SUCCESS] Sales Staff Added!\n"); break;
            case 4: {
                int id; printf(" Enter Staff ID to Edit: "); scanf("%d", &id); clearInput();
                for(int i=0; i<managerCount; i++) if(managers[i].id == id) { printf(" New Name: "); readLine(managers[i].name, 50); printf(" New Phone: "); readLine(managers[i].phone, 20); saveAllCSVFiles(); printf(" [SUCCESS] Updated!\n"); return; }
                for(int i=0; i<salesCount; i++) if(salesStaff[i].id == id) { printf(" New Name: "); readLine(salesStaff[i].name, 50); printf(" New Phone: "); readLine(salesStaff[i].phone, 20); saveAllCSVFiles(); printf(" [SUCCESS] Updated!\n"); return; }
                printf(" [ERROR] ID not found.\n"); break;
            }
            case 5: {
                int id; printf(" Enter Staff ID to Delete: "); scanf("%d", &id); clearInput();
                for(int i=0; i<managerCount; i++) if(managers[i].id == id) { for(int j=i; j<managerCount-1; j++) managers[j]=managers[j+1]; managerCount--; saveAllCSVFiles(); printf(" [SUCCESS] Deleted!\n"); return; }
                for(int i=0; i<salesCount; i++) if(salesStaff[i].id == id) { for(int j=i; j<salesCount-1; j++) salesStaff[j]=salesStaff[j+1]; salesCount--; saveAllCSVFiles(); printf(" [SUCCESS] Deleted!\n"); return; }
                printf(" [ERROR] ID not found.\n"); break;
            }
        }
    } while(ch != 6);
}

// =========================================================================
// PRODUCT & INVENTORY MANAGEMENT
// =========================================================================
void viewProducts() {
    printf("\n---------------------------------------------------------------------------------\n");
    printf("| %-5s | %-20s | %-10s | %-10s | %-10s |\n", "ID", "Product Name", "Stock", "Sell Price", "Cost");
    printf("---------------------------------------------------------------------------------\n");
    for (int i = 0; i < productCount; i++) {
        printf("| %-5d | %-20s | %-10d | %-10.2f | %-10.2f |\n", products[i].id, products[i].name, products[i].quantity, products[i].price, products[i].cost);
    }
    printf("---------------------------------------------------------------------------------\n");
}

void productMenu() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("             PRODUCT & INVENTORY MENU                    \n");
        printf("=========================================================\n");
        printf(" 1. View All Products\n 2. Add New Product\n 3. Edit Product\n 4. Delete Product\n 5. Restock Product (Add Stock)\n 6. Back\n");
        printf(" Enter choice: "); scanf("%d", &ch); clearInput();
        
        switch(ch) { 
            case 1: viewProducts(); break; 
            case 2: 
                printf(" ID: "); scanf("%d", &products[productCount].id); clearInput();
                printf(" Name: "); readLine(products[productCount].name, 50);
                printf(" Initial Qty: "); scanf("%d", &products[productCount].quantity);
                printf(" Selling Price: "); scanf("%f", &products[productCount].price);
                printf(" Cost Price: "); scanf("%f", &products[productCount].cost); clearInput();
                productCount++; saveAllCSVFiles(); printf(" [SUCCESS] Product Added!\n"); break;
            case 3: {
                int id; printf(" Enter Product ID to Edit: "); scanf("%d", &id); clearInput();
                for(int i=0; i<productCount; i++) if(products[i].id == id) { 
                    printf(" New Name (Old: %s): ", products[i].name); readLine(products[i].name, 50); 
                    printf(" New Price (Old: %.2f): ", products[i].price); scanf("%f", &products[i].price);
                    printf(" New Cost (Old: %.2f): ", products[i].cost); scanf("%f", &products[i].cost); clearInput();
                    saveAllCSVFiles(); printf(" [SUCCESS] Product Updated!\n"); return; 
                } printf(" [ERROR] ID not found.\n"); break;
            }
            case 4: {
                int id; printf(" Enter Product ID to Delete: "); scanf("%d", &id); clearInput();
                for(int i=0; i<productCount; i++) if(products[i].id == id) { 
                    for(int j=i; j<productCount-1; j++) products[j]=products[j+1]; 
                    productCount--; saveAllCSVFiles(); printf(" [SUCCESS] Product Deleted!\n"); return; 
                } printf(" [ERROR] ID not found.\n"); break;
            }
            case 5: {
                int id, qty; printf(" Enter Product ID to Restock: "); scanf("%d", &id); clearInput();
                for(int i=0; i<productCount; i++) if(products[i].id == id) { 
                    printf(" Current Stock: %d\n Add Quantity: ", products[i].quantity); scanf("%d", &qty); clearInput();
                    if (qty > 0) {
                        products[i].quantity += qty; 
                        char desc[100]; sprintf(desc, "Restocked %d units of %s", qty, products[i].name);
                        addTransaction("RESTOCK", products[i].id, desc, qty * products[i].cost);
                        saveAllCSVFiles(); printf(" [SUCCESS] Stock Updated! New Stock: %d\n", products[i].quantity); 
                    } else printf(" [ERROR] Invalid Quantity.\n");
                    return; 
                } printf(" [ERROR] ID not found.\n"); break;
            }
        }
    } while(ch != 6);
}

// =========================================================================
// ORDER MANAGEMENT
// =========================================================================
void viewOrders() {
    printf("\n---------------------------------------------------------------------------------\n");
    printf("| %-10s | %-20s | %-10s | %-5s | %-10s | %-10s |\n", "Order ID", "Customer", "Product ID", "Qty", "Total", "Paid");
    printf("---------------------------------------------------------------------------------\n");
    for (int i = 0; i < orderCount; i++) printf("| %-10d | %-20s | %-10d | %-5d | %-10.2f | %-10.2f |\n", orders[i].id, orders[i].customer, orders[i].productId, orders[i].qty, orders[i].totalAmount, orders[i].paidAmount);
    printf("---------------------------------------------------------------------------------\n");
}

void orderMenu() {
    int ch;
    do {
        printf("\n=========================================================\n");
        printf("                 ORDER MANAGEMENT MENU                   \n");
        printf("=========================================================\n");
        printf(" 1. View All Orders\n 2. Place New Order\n 3. Edit Order Qty\n 4. Delete Order\n 5. Back\n");
        printf(" Enter choice: "); scanf("%d", &ch); clearInput();
        
        switch(ch) { 
            case 1: viewOrders(); break; 
            case 2: {
                struct Order o;
                printf(" Order ID: "); scanf("%d", &o.id); clearInput();
                printf(" Customer Name: "); readLine(o.customer, 50);
                printf(" Product ID: "); scanf("%d", &o.productId);
                int pIndex = -1, cIndex = -1; 
                for(int i=0; i<productCount; i++) if(products[i].id == o.productId) pIndex = i;
                for(int i=0; i<customerCount; i++) if(strcmp(customers[i].name, o.customer) == 0) cIndex = i;
                
                if(pIndex == -1) { printf(" [ERROR] Invalid Product ID!\n"); break; }
                
                printf(" Quantity: "); scanf("%d", &o.qty); clearInput();
                if(o.qty > products[pIndex].quantity) { printf(" [ERROR] Insufficient Stock! Only %d left.\n", products[pIndex].quantity); break; }
                
                o.totalAmount = o.qty * products[pIndex].price;
                printf(" Total Bill: %.2f\n Enter Paid Amount: ", o.totalAmount); scanf("%f", &o.paidAmount); clearInput();
                
                if(o.paidAmount > o.totalAmount) o.paidAmount = o.totalAmount;
                
                float due = o.totalAmount - o.paidAmount;
                if(due > 0 && cIndex != -1) {
                    customers[cIndex].dueAmount += due;
                }
                
                products[pIndex].quantity -= o.qty; 
                orders[orderCount++] = o;
                
                char desc[100]; sprintf(desc, "Sold %d units of %s to %s", o.qty, products[pIndex].name, o.customer);
                addTransaction("SALE", o.id, desc, o.totalAmount);
                saveAllCSVFiles(); printf(" [SUCCESS] Order Placed! Total: %.2f BDT, Due: %.2f\n", o.totalAmount, due); break;
            }
            case 3: {
                int id, pIndex = -1; printf(" Enter Order ID to Edit: "); scanf("%d", &id); clearInput();
                for (int i = 0; i < orderCount; i++) {
                    if (orders[i].id == id) {
                        printf(" Current Qty: %d\n New Qty: ", orders[i].qty); int newQty; scanf("%d", &newQty); clearInput();
                        for(int p=0; p<productCount; p++) if(products[p].id == orders[i].productId) pIndex = p;
                        
                        if(newQty > orders[i].qty) {
                            int diff = newQty - orders[i].qty;
                            if(diff > products[pIndex].quantity) { printf(" [ERROR] Insufficient stock!\n"); break; }
                            products[pIndex].quantity -= diff;
                        } else if(newQty < orders[i].qty) {
                            int diff = orders[i].qty - newQty;
                            products[pIndex].quantity += diff;
                        }
                        orders[i].qty = newQty;
                        orders[i].totalAmount = newQty * products[pIndex].price;
                        saveAllCSVFiles(); printf(" [SUCCESS] Order Updated!\n"); return;
                    }
                } printf(" [ERROR] Order ID not found.\n"); break;
            }
            case 4: {
                int id; printf(" Enter Order ID to Delete: "); scanf("%d", &id); clearInput();
                for(int i=0; i<orderCount; i++) if(orders[i].id == id) { 
                    for(int j=i; j<orderCount-1; j++) orders[j]=orders[j+1]; 
                    orderCount--; saveAllCSVFiles(); printf(" [SUCCESS] Order Deleted!\n"); return; 
                } printf(" [ERROR] Order ID not found.\n"); break;
            }
        }
    } while(ch != 5);
}

// =========================================================================
// TRANSACTION HISTORY & REPORTING
// =========================================================================
void viewTransactions() {
    printf("\n-----------------------------------------------------------------------------------------\n");
    printf("| %-8s | %-10s | %-8s | %-35s | %-10s |\n", "Trans ID", "Type", "Ref ID", "Description", "Amount");
    printf("-----------------------------------------------------------------------------------------\n");
    for (int i = 0; i < transCount; i++) {
        printf("| %-8d | %-10s | %-8d | %-35s | %-10.2f |\n", transactions[i].transId, transactions[i].type, transactions[i].refId, transactions[i].description, transactions[i].amount);
    }
    printf("-----------------------------------------------------------------------------------------\n");
}

void generateInventoryReport() {
    int totalStock = 0;
    float totalRevenue = 0, totalCost = 0;
    for (int i = 0; i < productCount; i++) { totalStock += products[i].quantity; totalCost += (products[i].quantity * products[i].cost); }
    for (int i = 0; i < orderCount; i++) totalRevenue += orders[i].totalAmount;
    
    printf("\n=========================================================\n");
    printf("               MASTER INVENTORY REPORT                   \n");
    printf("=========================================================\n");
    printf(" Total Unique Products : %d\n", productCount);
    printf(" Total Items in Stock  : %d Units\n", totalStock);
    printf(" Total Cost Value      : %.2f BDT\n", totalCost);
    printf(" Total Revenue Generated: %.2f BDT\n", totalRevenue);
    printf(" Net Profit Estimate   : %.2f BDT\n", (totalRevenue - totalCost));
    printf("---------------------------------------------------------\n");
    printf(" LOW STOCK ALERTS (Stock < 5):\n");
    int alert = 0;
    for (int i = 0; i < productCount; i++) {
        if (products[i].quantity < 5) { printf("  [!] ALERT: %s is very low on stock (%d left)!\n", products[i].name, products[i].quantity); alert = 1; }
    }
    if (!alert) printf("  [OK] All products have healthy stock levels.\n");
    printf("=========================================================\n");
}

// =========================================================================
// MAIN DASHBOARD
// =========================================================================
void adminDashboard() {
    int choice;
    do {
        printf("\n=========================================================\n");
        printf("               MAIN ADMIN DASHBOARD                      \n");
        printf("=========================================================\n");
        printf(" 1. Customer Management (Add/Edit/Delete)\n");
        printf(" 2. Supplier Management (Add/Edit/Delete)\n");
        printf(" 3. Staff Management (Managers & Sales)\n");
        printf(" 4. Product & Inventory Management\n");
        printf(" 5. Order Management (Add/Edit/Delete)\n");
        printf(" 6. View Transaction History\n");
        printf(" 7. Generate Master Inventory Report\n");
        printf(" 8. Customer Due & Payment Management\n");  // NEW FEATURE
        printf(" 9. System Settings / Admin Profile\n");    // NEW FEATURE
        printf(" 10. Logout & Exit System\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: ");
        
        if (scanf("%d", &choice) != 1) { clearInput(); printf(" [ERROR] Invalid Input.\n"); continue; }
        clearInput();
        
        switch (choice) {
            case 1: customerMenu(); break;
            case 2: supplierMenu(); break;
            case 3: staffMenu(); break;
            case 4: productMenu(); break;
            case 5: orderMenu(); break;
            case 6: viewTransactions(); break;
            case 7: generateInventoryReport(); break;
            case 8: manageCustomerDues(); break;      // NEW FEATURE
            case 9: manageAdminProfile(); break;      // NEW FEATURE
            case 10: printf("\n [SYSTEM] Logging out safely. Have a nice day!\n"); break;
            default: printf(" [ERROR] Invalid Choice! Try Again.\n");
        }
    } while (choice != 10);
}

int main() {
    login();
    saveAllCSVFiles(); 
    adminDashboard();
    return 0;
}