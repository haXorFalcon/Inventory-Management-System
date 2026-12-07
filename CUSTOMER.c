#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#endif

#define MAX_CUSTOMERS 50
#define MAX_PRODUCTS 50
#define MAX_CART 10

// =========================================================================
// STRUCTURES
// =========================================================================
struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
};

struct Customer {
    int id;
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char password[50];
};

struct CartItem {
    int productId;
    int qty;
};

// =========================================================================
// GLOBAL DATA
// =========================================================================
struct Product products[MAX_PRODUCTS] = {
    {101, "Gaming Keyboard", 20, 1500},
    {102, "Wireless Mouse", 30, 800},
    {103, "24-inch Monitor", 10, 12000},
    {104, "RGB Headphone", 15, 2500}
};
int productCount = 4;

struct Customer customers[MAX_CUSTOMERS];
int customerCount = 0;

struct CartItem cart[MAX_CART];
int cartCount = 0;

struct Customer currentCustomer;
int isLoggedIn = 0;

// =========================================================================
// UTILITY FUNCTIONS
// =========================================================================
void clearInput() { int ch; while ((ch = getchar()) != '\n' && ch != EOF); }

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

// FIXED PASSWORD FUNCTION
void getPassword(char pass[], int show) {
    int i = 0, ch;
    printf(" Password: ");
    
#ifdef _WIN32
    while (1) {
        ch = _getch(); // Use _getch for Windows
        if (ch == 13) break; // Enter key
        if (ch == 8 && i > 0) { // Backspace
            i--; 
            printf("\b \b");
        }
        else if (ch >= 32 && ch <= 126 && i < 49) {
            pass[i++] = (char)ch;
            if (show == 1) printf("%c", ch);
            else printf("*");
        }
    }
    pass[i] = '\0'; 
    printf("\n");
#else
    // Fallback for Linux/Mac (VS Code standard terminal)
    if (fgets(pass, 50, stdin) != NULL) {
        pass[strcspn(pass, "\n")] = '\0';
    }
#endif
}

// =========================================================================
// 1. REGISTRATION & LOGIN
// =========================================================================
void registerCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf(" [ERROR] Customer limit reached!\n");
        return;
    }

    struct Customer c;
    printf("\n=========================================================\n");
    printf("             CUSTOMER REGISTRATION                       \n");
    printf("=========================================================\n");

    printf(" Enter Name: "); 
    scanf(" %49[^\n]", c.name);
    
    printf(" Enter Phone: "); 
    scanf("%19s", c.phone);
    
    printf(" Enter Address: "); 
    scanf(" %99[^\n]", c.address);

    while (1) {
        printf(" Enter Email: "); 
        scanf("%49s", c.email);
        if (!validEmail(c.email)) {
            printf(" [ERROR] Invalid Email Format! (e.g., customer@gmail.com)\n");
            continue;
        }
        int dup = 0;
        for (int i = 0; i < customerCount; i++) {
            if (strcmp(customers[i].email, c.email) == 0) { dup = 1; break; }
        }
        if (dup) { printf(" [ERROR] Email already registered!\n"); continue; }
        break;
    }

    int show;
    printf(" Show Password? (1=Yes, 0=No): "); 
    scanf("%d", &show); 
    clearInput(); // Clears the Enter key from buffer

    if (show != 1) show = 0;
    getPassword(c.password, show);

    c.id = 1000 + customerCount + 1;
    customers[customerCount++] = c;

    printf("\n [SUCCESS] Registration Successful! Your Customer ID: %d\n", c.id);
    printf(" Please Login to continue.\n");
}

int loginCustomer() {
    char email[50], pass[50];
    int show;

    printf("\n=========================================================\n");
    printf("                CUSTOMER LOGIN                           \n");
    printf("=========================================================\n");

    printf(" Email: "); 
    scanf("%49s", email);
    
    if (!validEmail(email)) { 
        printf(" [ERROR] Invalid Email Format!\n"); 
        clearInput();
        return 0; 
    }

    printf(" Show Password? (1=Yes, 0=No): "); 
    scanf("%d", &show); 
    clearInput(); // Clears the Enter key from buffer

    if (show != 1) show = 0;
    getPassword(pass, show);

    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].email, email) == 0 && strcmp(customers[i].password, pass) == 0) {
            currentCustomer = customers[i];
            isLoggedIn = 1;
            cartCount = 0;
            printf("\n [SUCCESS] Welcome, %s!\n", currentCustomer.name);
            return 1;
        }
    }
    printf("\n [ERROR] Invalid Email or Password!\n");
    return 0;
}

// =========================================================================
// DASHBOARD FUNCTIONS
// =========================================================================
void myProfile() {
    int ch;
    do {
        printf("\n--- 1. MY PROFILE ---\n");
        printf(" 1. View Profile\n 2. Edit Profile\n 3. Back\n");
        printf(" Enter Choice: "); scanf("%d", &ch); clearInput();

        if (ch == 1) {
            printf("\n ID: %d\n Name: %s\n Email: %s\n Phone: %s\n Address: %s\n", 
                   currentCustomer.id, currentCustomer.name, currentCustomer.email, currentCustomer.phone, currentCustomer.address);
        }
        else if (ch == 2) {
            printf(" New Name (Old: %s): ", currentCustomer.name); scanf(" %49[^\n]", currentCustomer.name);
            printf(" New Phone (Old: %s): ", currentCustomer.phone); scanf("%19s", currentCustomer.phone);
            printf(" New Address (Old: %s): ", currentCustomer.address); scanf(" %99[^\n]", currentCustomer.address);
            
            for(int i = 0; i < customerCount; i++) {
                if(customers[i].id == currentCustomer.id) {
                    customers[i] = currentCustomer;
                    break;
                }
            }
            printf(" [SUCCESS] Profile Updated Successfully!\n");
        }
    } while (ch != 3);
}

void viewProducts() {
    printf("\n--- 2. AVAILABLE PRODUCTS ---\n");
    printf(" %-5s | %-20s | %-10s | %-10s\n", "ID", "Product Name", "Stock", "Price");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < productCount; i++) {
        printf(" %-5d | %-20s | %-10d | %.2f BDT\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

void addToCart() {
    int pId, qty;
    printf("\n--- 3. ADD TO CART ---\n");
    printf(" Enter Product ID: "); scanf("%d", &pId);
    
    int pIndex = -1;
    for(int i=0; i<productCount; i++) if(products[i].id == pId) pIndex = i;
    
    if(pIndex == -1) { printf(" [ERROR] Invalid Product ID!\n"); return; }
    if(products[pIndex].quantity == 0) { printf(" [ERROR] Product Out of Stock!\n"); return; }

    printf(" Enter Quantity: "); scanf("%d", &qty); clearInput();
    if(qty <= 0 || qty > products[pIndex].quantity) { printf(" [ERROR] Invalid Quantity or Not enough stock!\n"); return; }

    for(int i=0; i<cartCount; i++) {
        if(cart[i].productId == pId) {
            cart[i].qty += qty;
            printf(" [SUCCESS] Cart updated! New Qty: %d\n", cart[i].qty);
            return;
        }
    }

    if(cartCount >= MAX_CART) { printf(" [ERROR] Cart is Full!\n"); return; }

    cart[cartCount].productId = pId;
    cart[cartCount].qty = qty;
    cartCount++;
    printf(" [SUCCESS] Added to Cart!\n");
}

void viewCart() {
    int ch;
    do {
        printf("\n--- 4. MY CART ---\n");
        if(cartCount == 0) {
            printf(" Your cart is empty.\n");
            return;
        }

        float total = 0;
        printf(" %-5s | %-20s | %-10s | %-10s | %-10s\n", "ID", "Product Name", "Qty", "Price", "Subtotal");
        printf("-------------------------------------------------------------------------\n");
        for(int i=0; i<cartCount; i++) {
            for(int j=0; j<productCount; j++) {
                if(products[j].id == cart[i].productId) {
                    float sub = cart[i].qty * products[j].price;
                    total += sub;
                    printf(" %-5d | %-20s | %-10d | %-10.2f | %.2f\n", products[j].id, products[j].name, cart[i].qty, products[j].price, sub);
                    break;
                }
            }
        }
        printf("-------------------------------------------------------------------------\n");
        printf(" Total Amount: %.2f BDT\n", total);

        printf("\n 1. Remove Item from Cart\n 2. Back\n");
        printf(" Enter Choice: "); scanf("%d", &ch); clearInput();

        if(ch == 1) {
            int pId; printf(" Enter Product ID to Remove: "); scanf("%d", &pId); clearInput();
            for(int i=0; i<cartCount; i++) {
                if(cart[i].productId == pId) {
                    for(int j=i; j<cartCount-1; j++) cart[j] = cart[j+1];
                    cartCount--;
                    printf(" [SUCCESS] Item removed from cart!\n");
                    break;
                }
            }
        }
    } while (ch != 2);
}

void checkout() {
    if(cartCount == 0) { printf(" [ERROR] Cart is empty! Add products first.\n"); return; }
    
    float total = 0;
    for(int i=0; i<cartCount; i++) {
        for(int j=0; j<productCount; j++) {
            if(products[j].id == cart[i].productId) {
                total += cart[i].qty * products[j].price;
                products[j].quantity -= cart[i].qty;
                break;
            }
        }
    }
    
    printf("\n--- 5. CHECKOUT ---\n");
    printf(" Total Bill: %.2f BDT\n", total);
    printf(" [SUCCESS] Order Placed Successfully! Thank you for shopping.\n");
    
    cartCount = 0;
}

void orderHistory() {
    printf("\n--- 6. MY ORDER HISTORY ---\n");
    printf(" 1. Order #1001 | 2 Items | 3200 BDT | Delivered\n");
}

void changePassword() {
    char oldPass[50], newPass[50];
    printf("\n--- 7. CHANGE PASSWORD ---\n");
    printf(" Enter Old Password: "); getPassword(oldPass, 0);
    
    if(strcmp(oldPass, currentCustomer.password) != 0) {
        printf(" [ERROR] Incorrect Old Password!\n"); return;
    }

    printf(" Enter New Password: "); getPassword(newPass, 0);
    strcpy(currentCustomer.password, newPass);
    
    for(int i = 0; i < customerCount; i++) {
        if(customers[i].id == currentCustomer.id) {
            strcpy(customers[i].password, newPass);
            break;
        }
    }
    printf(" [SUCCESS] Password Changed Successfully!\n");
}

void contactSupport() {
    printf("\n--- 8. CONTACT SUPPORT ---\n");
    printf(" Email: support@shop.com\n");
    printf(" Phone: Not configured\n");
}

// =========================================================================
// DASHBOARD MENU
// =========================================================================
void customerDashboard() {
    int choice;
    do {
        printf("\n=========================================================\n");
        printf("               CUSTOMER DASHBOARD                        \n");
        printf("               Welcome, %-15s                \n", currentCustomer.name);
        printf("=========================================================\n");
        printf(" 1. My Profile (View/Edit)\n");
        printf(" 2. View Available Products\n");
        printf(" 3. Add Product to Cart\n");
        printf(" 4. View Cart & Remove\n");
        printf(" 5. Checkout (Place Order)\n");
        printf(" 6. View Order History\n");
        printf(" 7. Change Password\n");
        printf(" 8. Contact Support\n");
        printf(" 9. Logout\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: ");
        
        if (scanf("%d", &choice) != 1) { clearInput(); printf(" [ERROR] Invalid Input!\n"); continue; }
        clearInput();

        switch (choice) {
            case 1: myProfile(); break;
            case 2: viewProducts(); break;
            case 3: addToCart(); break;
            case 4: viewCart(); break;
            case 5: checkout(); break;
            case 6: orderHistory(); break;
            case 7: changePassword(); break;
            case 8: contactSupport(); break;
            case 9: printf("\n [SYSTEM] Logging out...\n"); isLoggedIn = 0; break;
            default: printf(" [ERROR] Invalid Choice!\n");
        }
    } while (choice != 9);
}

// =========================================================================
// MAIN FUNCTION
// =========================================================================
int main() {
    int choice;
    
    do {
        printf("\n=========================================================\n");
        printf("             E-COMMERCE CUSTOMER PORTAL                  \n");
        printf("=========================================================\n");
        printf(" 1. Register (New Customer)\n");
        printf(" 2. Login\n");
        printf(" 3. Exit\n");
        printf("---------------------------------------------------------\n");
        printf(" Enter Choice: ");
        
        if (scanf("%d", &choice) != 1) { clearInput(); continue; }
        clearInput();

        switch(choice) {
            case 1: registerCustomer(); break;
            case 2: if(loginCustomer()) customerDashboard(); break;
            case 3: printf("\n Thank You! Exiting...\n"); return 0;
            default: printf(" [ERROR] Invalid Choice!\n");
        }
    } while(1);

    return 0;
}