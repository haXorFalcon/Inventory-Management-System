#ifndef MODELS_H
#define MODELS_H

#define MAX_PRODUCTS 5000
#define MAX_SUPPLIERS 500
#define MAX_TRANSACTIONS 50000
#define LOW_STOCK_DEFAULT 10
#define RECENT_TRANS_DEFAULT 10

#define DATA_DIR "data"
#define PRODUCTS_FILE "data/products.dat"
#define SUPPLIERS_FILE "data/suppliers.dat"
#define TRANSACTIONS_FILE "data/transactions.dat"

/* Record structures matching SRS Section 3.4 */
typedef struct {
    int id;
    char name[50];
    int quantity;
    float purchasePrice;
    float sellingPrice;
    int supplierId; /* 0 if none */
} Product;

typedef struct {
    int transId;
    char type; /* 'P' purchase, 'S' sale */
    int productId;
    int quantity;
    float unitPrice;
    float totalAmount;
    char dateTime[20]; /* DD-MM-YYYY HH:MM */
} Transaction;

typedef struct {
    int id;
    char name[50];
    char phone[20];
    char email[50];
    char address[100];
} Supplier;

typedef enum {
    ROLE_NONE = -1,
    ROLE_ADMIN = 1,
    ROLE_STAFF = 2,
    ROLE_MANAGEMENT = 3
} UserRole;

/* Main application state holding all loaded records in memory */
typedef struct {
    Product products[MAX_PRODUCTS];
    int productCount;
    Supplier suppliers[MAX_SUPPLIERS];
    int supplierCount;
    int nextTransId;
} InventoryState;

#endif /* MODELS_H */
