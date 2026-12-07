#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#endif

#define MAX_STAFF 50
#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 100
#define MAX_ORDERS 100

// =========================================================================
// STRUCTURES
// =========================================================================
struct Employee {
    int id;
    char name[50];
    char username[50];
    unsigned long passwordHash;
};

struct Product {
    int id;
    char name[50];
    int qty;
    float price;
};

struct Customer {
    int id;
    char name[50];
    char phone[20];
};

struct Order {
    int orderId;
    char customerName[50];
    int productId;
    int qty;
    float totalAmount;
};

// =========================================================================
// GLOBAL DATA
// =========================================================================
struct Employee staff[MAX_STAFF];
int staffCount = 0;

struct Product products[MAX_PRODUCTS] = {
    {101, "Keyboard", 20, 800.0},
    {102, "Mouse", 15, 400.0},
    {103, "Monitor", 10, 8500.0}
};
int productCount = 3;

struct Customer customers[MAX_CUSTOMERS] = {
    {1, "Customer 1", ""},
    {2, "Customer 2", ""}
};
int customerCount = 2;

struct Order orders[MAX_ORDERS];
int orderCount = 0;

// =========================================================================
// UTILITY FUNCTIONS
// =========================================================================
void clearInput() { int ch; while ((ch = getchar()) != '\n' && ch != EOF); }

void readLine(char s[], int size) {
    if (fgets(s, size, stdin) != NULL) {
        s[strcspn(s, "\n")] = '\0';
    }
}

int readNumber() {
    int num;
    if (scanf("%d", &num) != 1) {
        clearInput();
        return -1;
    }
    clearInput();
    return num;
}

unsigned long hashPassword(char pass[]) {
    unsigned long hash = 5381;
    for (int i = 0; pass[i] != '\0'; i++) {
        hash = hash * 33 + pass[i];
    }
    return hash;
}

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

void getPassword(char pass[], int show) {
    int i = 0, ch;
    printf(" Password: ");
#ifdef _WIN32
    while (1) {
        ch = _getch();
        if (ch == 13) break; // Enter
        if (ch == 8 && i > 0) { i--; printf("\b \b"); }
        else if (ch >= 32 && ch <= 126 && i < 49) {
            pass[i++] = ch;
            if (show == 1) printf("%c", ch);
            else printf("*");
        }
    }
    pass[i] = '\0';
    printf("\n");
#else
    readLine(pass, 50);
#endif
}

// =========================================================================
// 1. REGISTRATION & LOGIN
// =========================================================================
void registration() {
    if (staffCount >= MAX_STAFF) {
        printf(" [ERROR] Staff limit reached!\n");
        return;
    }

    struct Employee e;
    printf("\n=========================================================\n");
    printf("             SALES STAFF REGISTRATION                    \n");
    printf("=========================================================\n");

    printf(" Enter Name: ");
    readLine(e.name, 50);

    while (1) {
        printf(" Username (Email): ");
        readLine(e.username, 50);
        
        if (!validEmail(e.username)) {
            printf(" [ERROR] Invalid Email Format! (e.g., staff@gmail.com)\n");
            continue;
        }
        
        int dup = 0;
        for (int i = 0; i < staffCount; i++) {
            if (strcmp(staff[i].username, e.username) == 0) { dup = 1; break; }
        }
        if (dup) { printf(" [ERROR] Email already registered!\n"); continue; }
        break;
    }

    int show;
    printf(" Show Password? (1=Yes, 0=No): ");
    show = readNumber();
    if (show != 1) show = 0;

    char pass[50];
    getPassword(pass, show);

    if (strlen(pass) == 0) {
        printf(" [ERROR] Password cannot be empty!\n");
        return;
    }

    e.id = 401 + staffCount;
    e.passwordHash = hashPassword(pass);
    staff[staffCount++] = e;

    printf("\n [SUCCESS] Registration Successful! Your Employee ID: %d\n", e.id);
    printf(" Please Login to continue.\n");
}

int login() {
    char username[50], pass[50];
    int show;

    printf("\n=========================================================\n");
    printf("                SALES STAFF LOGIN                        \n");
    printf("=========================================================\n");

    printf(" Email: ");
    readLine(username, 50);
    if (!validEmail(username)) {
        printf(" [ERROR] Invalid Email Format!\n");
        return -1;
    }

    printf(" Show Password? (1=Yes, 0=No): ");
    show = readNumber();
    if (show != 1) show = 0;

    getPassword(pass, show);

    for (int i = 0; i < staffCount; i++) {
        if (strcmp(username, staff[i].username) == 0 && hashPassword(pass) == staff[i].passwordHash) {
            printf("\n [SUCCESS] Login Successful! Welcome, %s\n", staff[i].name);
            return i;
        }
    }

    printf("\n [ERROR] Wrong Email or Password!\n");
    return -1;
}

// =========================================================================
// DASHBOARD TASKS
// =========================================================================

void myProfile(int index) {
    int ch;
    do {
        printf("\n--- 1. MY PROFILE ---\n");
        printf(" 1. View Profile\n 2. Edit Profile\n 3. Back\n");
        printf(" Enter Choice: "); 
        ch = readNumber();

        if (ch == 1) {
            printf("\n ID: %d\n Name: %s\n Email: %s\n Role: Sales Staff\n", staff[index].id, staff[index].name, staff[index].username);
        } else if (ch == 2) {
            printf(" New Name (Old: %s): ", staff[index].name);
            readLine(staff[index].name, 50);
            printf(" [SUCCESS] Profile Updated!\n");
        }
    } while (ch != 3);
}

void manageProducts() {
    int ch;
    do {
        printf("\n--- 2. MANAGE PRODUCTS ---\n");
        printf(" 1. View Products\n 2. Add Product\n 3. Edit Product\n 4. Delete Product\n 5. Back\n");
        printf(" Enter Choice: "); 
        ch = readNumber();

        if (ch == 1) {
            printf("\n %-5s | %-20s | %-10s | %-10s\n", "ID", "Name", "Qty", "Price");
            for (int i = 0; i < productCount; i++)
                printf(" %-5d | %-20s | %-10d | %.2f\n", products[i].id, products[i].name, products[i].qty, products[i].price);
        }
        else if (ch == 2) {
            if (productCount >= MAX_PRODUCTS) { printf(" [ERROR] Limit reached!\n"); continue; }
            printf(" Enter ID: "); products[productCount].id = readNumber();
            printf(" Enter Name: "); readLine(products[productCount].name, 50);
            printf(" Enter Qty: "); products[productCount].qty = readNumber();
            printf(" Enter Price: "); scanf("%f", &products[productCount].price); clearInput();
            productCount++;
            printf(" [SUCCESS] Product Added!\n");
        }
        else if (ch == 3) {
            printf(" Enter Product ID to Edit: "); int id = readNumber();
            for (int i = 0; i < productCount; i++) {
                if (products[i].id == id) {
                    printf(" New Name: "); readLine(products[i].name, 50);
                    printf(" New Qty: "); products[i].qty = readNumber();
                    printf(" New Price: "); scanf("%f", &products[i].price); clearInput();
                    printf(" [SUCCESS] Product Updated!\n"); break;
                }
            }
        }
        else if (ch == 4) {
            printf(" Enter Product ID to Delete: "); int id = readNumber();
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

void manageCustomers() {
    int ch;
    do {
        printf("\n--- 3. MANAGE CUSTOMERS ---\n");
        printf(" 1. View Customers\n 2. Add Customer\n 3. Edit Customer\n 4. Delete Customer\n 5. Back\n");
        printf(" Enter Choice: "); 
        ch = readNumber();

        if (ch == 1) {
            printf("\n %-5s | %-20s | %-15s\n", "ID", "Name", "Phone");
            for (int i = 0; i < customerCount; i++)
                printf(" %-5d | %-20s | %-15s\n", customers[i].id, customers[i].name, customers[i].phone);
        }
        else if (ch == 2) {
            if (customerCount >= MAX_CUSTOMERS) { printf(" [ERROR] Limit reached!\n"); continue; }
            printf(" Enter ID: "); customers[customerCount].id = readNumber();
            printf(" Enter Name: "); readLine(customers[customerCount].name, 50);
            printf(" Enter Phone: "); readLine(customers[customerCount].phone, 20);
            customerCount++;
            printf(" [SUCCESS] Customer Added!\n");
        }
        else if (ch == 3) {
            printf(" Enter Customer ID to Edit: "); int id = readNumber();
            for (int i = 0; i < customerCount; i++) {
                if (customers[i].id == id) {
                    printf(" New Name: "); readLine(customers[i].name, 50);
                    printf(" New Phone: "); readLine(customers[i].phone, 20);
                    printf(" [SUCCESS] Customer Updated!\n"); break;
                }
            }
        }
        else if (ch == 4) {
            printf(" Enter Customer ID to Delete: "); int id = readNumber();
            for (int i = 0; i < customerCount; i++) {
                if (customers[i].id == id) {
                    for (int j = i; j < customerCount - 1; j++) customers[j] = customers[j + 1];
                    customerCount--;
                    printf(" [SUCCESS] Customer Deleted!\n"); break;
                }
            }
        }
    } while (ch != 5);
}

void manageOrders() {
    int ch;
    do {
        printf("\n--- 4. MANAGE ORDERS ---\n");
        printf(" 1. View Orders\n 2. Create Order\n 3. Edit Order\n 4. Delete Order\n 5. Back\n");
        printf(" Enter Choice: "); 
        ch = readNumber();

        if (ch == 1) {
            printf("\n %-8s | %-15s | %-10s | %-10s\n", "Order ID", "Customer", "Qty", "Total");
            for (int i = 0; i < orderCount; i++)
                printf(" %-8d | %-15s | %-10d | %.2f\n", orders[i].orderId, orders[i].customerName, orders[i].qty, orders[i].totalAmount);
        }
        else if (ch == 2) {
            if (orderCount >= MAX_ORDERS) { printf(" [ERROR] Limit reached!\n"); continue; }
            printf(" Enter Order ID: "); orders[orderCount].orderId = readNumber();
            printf(" Enter Customer Name: "); readLine(orders[orderCount].customerName, 50);
            printf(" Enter Product ID: "); orders[orderCount].productId = readNumber();
            printf(" Enter Quantity: "); orders[orderCount].qty = readNumber();
            
            for (int i = 0; i < productCount; i++) {
                if (products[i].id == orders[orderCount].productId) {
                    orders[orderCount].totalAmount = products[i].price * orders[orderCount].qty;
                    break;
                }
            }
            orderCount++;
            printf(" [SUCCESS] Order Created!\n");
        }
        else if (ch == 3) {
            printf(" Enter Order ID to Edit: "); int id = readNumber();
            for (int i = 0; i < orderCount; i++) {
                if (orders[i].orderId == id) {
                    printf(" New Customer Name: "); readLine(orders[i].customerName, 50);
                    printf(" New Quantity: "); orders[i].qty = readNumber();
                    for (int j = 0; j < productCount; j++) {
                        if (products[j].id == orders[i].productId) {
                            orders[i].totalAmount = products[j].price * orders[i].qty;
                            break;
                        }
                    }
                    printf(" [SUCCESS] Order Updated!\n"); break;
                }
            }
        }
        else if (ch == 4) {
            printf(" Enter Order ID to Delete: "); int id = readNumber();
            for (int i = 0; i < orderCount; i++) {
                if (orders[i].orderId == id) {
                    for (int j = i; j < orderCount - 1; j++) orders[j] = orders[j + 1];
                    orderCount--;
                    printf(" [SUCCESS] Order Deleted!\n"); break;
                }
            }
        }
    } while (ch != 5);
}

void salesReport() {
    printf("\n--- 5. SALES REPORT ---\n");
    float totalSales = 0;
    for(int i=0; i<orderCount; i++) totalSales += orders[i].totalAmount;
    printf(" Total Orders: %d\n", orderCount);
    printf(" Total Sales : %.2f BDT\n", totalSales);
}

void lowStockAlert() {
    printf("\n--- 6. LOW STOCK ALERT ---\n");
    int alert = 0;
    for(int i=0; i<productCount; i++) {
        if(products[i].qty < 5) {
            printf(" [!] %s is low on stock (%d left)\n", products[i].name, products[i].qty);
            alert = 1;
        }
    }
    if(!alert) printf(" All products have healthy stock.\n");
}

void changePassword(int index) {
    char oldPass[50], newPass[50];
    printf("\n--- 7. CHANGE PASSWORD ---\n");
    printf(" Enter Old Password: "); getPassword(oldPass, 0);
    
    if(hashPassword(oldPass) != staff[index].passwordHash) {
        printf(" [ERROR] Incorrect Old Password!\n"); return;
    }

    printf(" Enter New Password: "); getPassword(newPass, 0);
    staff[index].passwordHash = hashPassword(newPass);
    printf(" [SUCCESS] Password Changed Successfully!\n");
}

void systemInfo() {
    printf("\n--- 8. SYSTEM INFO ---\n");
    printf(" Total Registered Staff : %d\n", staffCount);
    printf(" Total Products Managed : %d\n", productCount);
    printf(" Total Customers        : %d\n", customerCount);
    printf(" Total Orders Processed : %d\n", orderCount);
}

// =========================================================================
// DASHBOARD MENU
// =========================================================================
void dashboard(int index) {
    int choice;
    do {
        printf("\n=========================================================\n");
        printf("             SALES STAFF DASHBOARD                       \n");
        printf("             Welcome, %-15s                 \n", staff[index].name);
        printf("=========================================================\n");
        printf(" 1. My Profile (View/Edit)\n");
        printf(" 2. Manage Products (Add/Edit/Delete)\n");
        printf(" 3. Manage Customers (Add/Edit/Delete)\n");
        printf(" 4. Manage Orders (Add/Edit/Delete)\n");
        printf(" 5. View Sales Report\n");
        printf(" 6. Low Stock Alert\n");
        printf(" 7. Change Password\n");
        printf(" 8. System Info\n");
        printf(" 9. Logout\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: ");
        
        choice = readNumber();

        switch (choice) {
            case 1: myProfile(index); break;
            case 2: manageProducts(); break;
            case 3: manageCustomers(); break;
            case 4: manageOrders(); break;
            case 5: salesReport(); break;
            case 6: lowStockAlert(); break;
            case 7: changePassword(index); break;
            case 8: systemInfo(); break;
            case 9: printf("\n [SYSTEM] Logging out...\n"); break;
            default: printf(" [ERROR] Invalid Choice!\n");
        }
    } while (choice != 9);
}

// =========================================================================
// MAIN FUNCTION
// =========================================================================
int main() {
    int choice, index;
    do {
        printf("\n=========================================================\n");
        printf("               SALES STAFF PORTAL                        \n");
        printf("=========================================================\n");
        printf(" 1. Registration\n");
        printf(" 2. Login\n");
        printf(" 3. Exit\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: ");
        
        choice = readNumber();

        switch (choice) {
            case 1: registration(); break;
            case 2: 
                index = login();
                if (index != -1) dashboard(index);
                break;
            case 3: printf("\n Thank You! Exiting...\n"); break;
            default: printf(" [ERROR] Invalid Choice!\n");
        }
    } while (choice != 3);

    return 0;
}