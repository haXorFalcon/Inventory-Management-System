#include <windows.h>
#include<stdio.h>
#include<time.h>
#include<conio.h>
#include<string.h>
#include<stdlib.h>
#include<limits.h>
#include <errno.h>
#include <math.h>
#include <ctype.h>

#define LOW_STOCK_THRESHOLD 10


int Password(void);
void mainmenu(int isAdmin);
void products(int isAdmin);
void view(int isAdmin);
void addProduct(int isAdmin);
void deleteProduct(int isAdmin);
void updateProduct(int isAdmin);
void search(int isAdmin);
void stockin(int isAdmin);
void stockout(int isAdmin);
void suppliers(int isAdmin);
void addSupplier(int isAdmin);
void updateSupplier(int isAdmin);
void deleteSupplier(int isAdmin);
void viewSuppliers(int isAdmin);
void transactions(int isAdmin);
void viewTransactions(int isAdmin, const char *filterType);
void reports(int isAdmin);
void reportStockValue(int isAdmin);
void reportLowStock(int isAdmin);
void reportRecentTransactions(int isAdmin);

COORD coord = {0, 0}; // sets coordinates to 0,0
void gotoxy (int x, int y)
{
        coord.X = x; coord.Y = y; // X and Y coordinates
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

typedef struct
{
    int id;
    char name[50];
    char phone[20];
    char email[50];
    char address[100];
} Supplier;

typedef struct
{
    int id;
    char name[50];
    int quantity;
    float purchasePrice;
    float sellingPrice;
    int supplierId; /* 0 if none */
} Product;

typedef struct
{
    int id;
    char type[12];
    char productName[50];
    char supplier[50];
    int quantity;
    char date[30];
} PurchaseTransaction;

typedef enum {
    ROLE_NONE = -1,
    ROLE_ADMIN = 1,
    ROLE_STAFF = 2,
    ROLE_MANAGEMENT = 3
} UserRole;

typedef struct {
    const char *username;
    const char *password;
    UserRole role;
} UserAccount;

static const UserAccount ACCOUNTS[] = {
    {"admin",   "1234",       ROLE_ADMIN},
    {"staff",   "staff123",   ROLE_STAFF},
    {"user",    "user123",    ROLE_STAFF},
    {"manager", "manager123", ROLE_MANAGEMENT}
};

static const int ACCOUNT_COUNT = (int)(sizeof(ACCOUNTS) / sizeof(ACCOUNTS[0]));

const char *getRoleName(int role);
int authenticateUser(const char *username, const char *password);

int main()
{
      int userRole = Password();

      if (userRole != ROLE_NONE)
      {
          mainmenu(userRole);
      }
   return 0;

}

 
typedef enum {
    ACT_PRODUCTS = 1,
    ACT_VIEW,
    ACT_SEARCH,
    ACT_STOCK_IN,
    ACT_STOCK_OUT,
    ACT_SUPPLIERS,
    ACT_TRANSACTIONS,
    ACT_REPORTS,
    ACT_EXIT
} MenuAction;

typedef struct {
    const char *label;
    MenuAction action;
    int allowedRoles; /* bitmask: 1=ADMIN, 2=STAFF, 4=MGMT */
} MenuItem;

static const MenuItem ALL_MENU_ITEMS[] = {
    {"Products",          ACT_PRODUCTS,     (1 << 0)},
    {"View Products",     ACT_VIEW,         (1 << 0) | (1 << 1) | (1 << 2)},
    {"Search Products",   ACT_SEARCH,       (1 << 0) | (1 << 1) | (1 << 2)},
    {"Stock In",          ACT_STOCK_IN,     (1 << 0)},
    {"Stock Out",         ACT_STOCK_OUT,    (1 << 0) | (1 << 1)},
    {"Suppliers",         ACT_SUPPLIERS,    (1 << 0)},
    {"Transactions",      ACT_TRANSACTIONS, (1 << 0) | (1 << 2)},
    {"Reports",           ACT_REPORTS,      (1 << 0) | (1 << 2)},
    {"Close Application", ACT_EXIT,         (1 << 0) | (1 << 1) | (1 << 2)}
};

static int roleBit(int userRole)
{
    switch (userRole) {
        case ROLE_ADMIN:      return (1 << 0);
        case ROLE_STAFF:      return (1 << 1);
        case ROLE_MANAGEMENT: return (1 << 2);
        default:              return 0;
    }
}

void mainmenu(int userRole)
{
    MenuItem visible[9];
    int visibleCount = 0;
    int rBit = roleBit(userRole);
    int totalItems = (int)(sizeof(ALL_MENU_ITEMS) / sizeof(ALL_MENU_ITEMS[0]));

    for (int i = 0; i < totalItems; i++)
    {
        if (ALL_MENU_ITEMS[i].allowedRoles & rBit)
        {
            visible[visibleCount++] = ALL_MENU_ITEMS[i];
        }
    }

    while (1)
    {
        system("cls");
        system("COLOR 07");

        gotoxy(25, 3);
        printf("\xC9");
        for(int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBB");

        gotoxy(25, 4);
        printf("\xBA        INVENTORY MANAGEMENT       \xBA");

        gotoxy(25, 5);
        printf("\xC8");
        for(int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");

        gotoxy(25, 6);
        printf("  Logged in as: %s", getRoleName(userRole));

        gotoxy(25, 7);
        printf("\xDA");
        for(int i = 0; i < 35; i++) printf("\xC4");
        printf("\xBF");

        gotoxy(25, 8);
        printf("\xB3           MAIN MENU               \xB3");

        gotoxy(25, 9);
        printf("\xC3");
        for(int i = 0; i < 35; i++) printf("\xC4");
        printf("\xB4");

        int row = 11;
        for (int i = 0; i < visibleCount; i++)
        {
            gotoxy(25, row);
            printf("\xB3   [%d]  %-27s\xB3", i + 1, visible[i].label);
            row += 2;
        }

        gotoxy(25, row);
        printf("\xC8");
        for(int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");

        gotoxy(25, row + 2);
        printf("  Enter your choice: ");

        int ch = getch();
        int idx = ch - '1';
        if (idx >= 0 && idx < visibleCount)
        {
            switch (visible[idx].action)
            {
                case ACT_PRODUCTS:     products(userRole);     return;
                case ACT_VIEW:         view(userRole);         return;
                case ACT_SEARCH:       search(userRole);       return;
                case ACT_STOCK_IN:     stockin(userRole);      return;
                case ACT_STOCK_OUT:    stockout(userRole);     return;
                case ACT_SUPPLIERS:    suppliers(userRole);    return;
                case ACT_TRANSACTIONS: transactions(userRole); return;
                case ACT_REPORTS:      reports(userRole);      return;
                case ACT_EXIT:
                    system("cls");
                    gotoxy(16, 3);
                    printf("Thanks for using the Program..");
                    gotoxy(10, 7);
                    exit(0);
            }
        }
        else
        {
            gotoxy(18, row + 4);
            printf("\033[31mWrong Entry!! Please re-enter correct option\033[0m");
            getch();
        }
    }
}

const char *getRoleName(int role)
{
    switch (role) {
        case ROLE_ADMIN:      return "Administrator";
        case ROLE_STAFF:      return "Store Staff";
        case ROLE_MANAGEMENT: return "Management";
        default:              return "Unknown";
    }
}

int authenticateUser(const char *username, const char *password)
{
    if (username == NULL || password == NULL) return ROLE_NONE;

    for (int i = 0; i < ACCOUNT_COUNT; i++) {
        if (strcmp(username, ACCOUNTS[i].username) == 0 &&
            strcmp(password, ACCOUNTS[i].password) == 0) {
            return ACCOUNTS[i].role;
        }
    }
    return ROLE_NONE;
}

int Password(void)
{
   char username[30];
   char password[30];
   int attempt;
   system("COLOR 0B");

   for (attempt = 1; attempt <= 3; attempt++)
   {
       system("cls");
       gotoxy(10, 4);
       printf("******************** Login Protected ********************");
       gotoxy(10, 5);
       printf("  Roles: admin/1234 | staff/staff123 | manager/manager123");
       gotoxy(15, 7);
       printf("Enter Username (Attempt %d/3): ", attempt);

       if (fgets(username, sizeof(username), stdin) == NULL) {
           return ROLE_NONE;
       }
       size_t len = strlen(username);
       if (len > 0 && username[len - 1] == '\n') {
           username[--len] = '\0';
       } else {
           int c;
           while ((c = getchar()) != '\n' && c != EOF) {
           }
       }
       if (len > 0 && username[len - 1] == '\r') {
           username[--len] = '\0';
       }

       gotoxy(15, 9);
       printf("Enter Password: ");

       {
           int i = 0;
           int ch;
           while (1)
           {
               ch = getch();
               if (ch == 13 || ch == 10) {
                   break;
               }
               if (ch == 0 || ch == 224) {
                   (void)getch(); /* discard extended key scan code */
                   continue;
               }
               if (ch == 8 || ch == 127) {
                   if (i > 0) {
                       i--;
                       printf("\b \b");
                   }
               } else if (ch >= 32 && ch <= 126 && i < (int)sizeof(password) - 1) {
                   password[i++] = (char)ch;
                   putch('*');
               }
           }
           password[i] = '\0';
       }

       int role = authenticateUser(username, password);
       if (role != ROLE_NONE) {
           gotoxy(15, 12);
           printf("Login successful! Welcome, %s (%s).", username, getRoleName(role));
           gotoxy(15, 14);
           printf("Press any key to continue...");
           getch();
           return role;
       }

       gotoxy(15, 12);
       printf("\aInvalid username or password.");
       if (attempt < 3)
       {
           printf(" Attempts remaining: %d", 3 - attempt);
           getch();
       }
   }

   system("cls");
   gotoxy(15, 7);
   printf("Three failed attempts. Exiting application.");
   getch();
   return ROLE_NONE;
}
void products(int userRole)
{
    while (1)
    {
        system("cls");
        gotoxy(25, 3);
        printf("\xC9");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBB");

        gotoxy(25, 4);
        printf("\xBA           PRODUCTS MENU          \xBA");

        gotoxy(25, 5);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");

        gotoxy(25, 8);
        printf("\xB3   [1]  Add Product                \xB3");
        gotoxy(25, 10);
        printf("\xB3   [2]  Delete Product             \xB3");
        gotoxy(25, 12);
        printf("\xB3   [3]  Update Product             \xB3");
        gotoxy(25, 14);
        printf("\xB3   [4]  Back to Main Menu          \xB3");
        gotoxy(25, 16);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");
        gotoxy(25, 18);
        printf("Enter your choice: ");

        switch (getch())
        {
            case '1':
                addProduct(userRole);
                return;
            case '2':
                deleteProduct(userRole);
                return;
            case '3':
                updateProduct(userRole);
                return;
            case '4':
                mainmenu(userRole);
                return;
            default:
                gotoxy(25, 20);
                printf("\aWrong entry.");
                getch();
                break;
        }
    }
}

void readName(char *name, int size)
{
    fgets(name, size, stdin);
    name[strcspn(name, "\r\n")] = '\0';
}

static int readProduct(FILE *fp, Product *product)
{
    char line[256];
    char *cursor, *end;
    long value;
    int nameLength = 0, closedQuote = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] != '\n' && !feof(fp))
        {
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF)
            {
            }
            return -1;
        }
        if (strncmp(line, "id,name,quantity,", 17) == 0)
            continue;

        cursor = line;
        errno = 0;
        value = strtol(cursor, &end, 10);
        if (end == cursor || errno == ERANGE || value <= 0 || value > INT_MAX || *end != ',')
            return -1;
        product->id = (int)value;
        cursor = end + 1;
        if (*cursor++ != '"')
            return -1;

        while (*cursor != '\0')
        {
            if (*cursor == '"')
            {
                if (cursor[1] == '"')
                {
                    if (nameLength >= (int)sizeof(product->name) - 1)
                        return -1;
                    product->name[nameLength++] = '"';
                    cursor += 2;
                }
                else
                {
                    cursor++;
                    closedQuote = 1;
                    break;
                }
            }
            else
            {
                if (nameLength >= (int)sizeof(product->name) - 1)
                    return -1;
                product->name[nameLength++] = *cursor++;
            }
        }
        if (!closedQuote || *cursor++ != ',' || nameLength == 0)
            return -1;
        product->name[nameLength] = '\0';

        errno = 0;
        value = strtol(cursor, &end, 10);
        if (end == cursor || errno == ERANGE || value < 0 || value > INT_MAX || *end != ',')
            return -1;
        product->quantity = (int)value;
        cursor = end + 1;

        errno = 0;
        product->purchasePrice = strtof(cursor, &end);
        if (end == cursor || errno == ERANGE || !isfinite(product->purchasePrice) ||
            product->purchasePrice <= 0.0f || *end != ',')
            return -1;
        cursor = end + 1;

        errno = 0;
        product->sellingPrice = strtof(cursor, &end);
        if (end == cursor || errno == ERANGE || !isfinite(product->sellingPrice) ||
            product->sellingPrice <= 0.0f)
            return -1;
        cursor = end;
        if (*cursor == ',')
        {
            cursor++;
            errno = 0;
            value = strtol(cursor, &end, 10);
            if (end == cursor || errno == ERANGE || value < 0 || value > INT_MAX)
                return -1;
            product->supplierId = (int)value;
            cursor = end;
        }
        else
        {
            product->supplierId = 0;
        }
        while (*cursor == '\r' || *cursor == '\n')
            cursor++;
        if (*cursor != '\0')
            return -1;
        return 1;
    }

    return ferror(fp) ? -1 : 0;
}

static int writeProductsHeader(FILE *fp)
{
    return fputs("id,name,quantity,purchase_price,selling_price,supplier_id\n", fp) >= 0;
}

static int writeProduct(FILE *fp, const Product *product)
{
    const char *character;

    if (fprintf(fp, "%d,\"", product->id) < 0)
        return 0;
    for (character = product->name; *character != '\0'; character++)
    {
        if (*character == '"' && fputc('"', fp) == EOF)
            return 0;
        if (fputc(*character, fp) == EOF)
            return 0;
    }
    return fprintf(fp, "\",%d,%.9g,%.9g,%d\n",
                   product->quantity, product->purchasePrice,
                   product->sellingPrice, product->supplierId) >= 0;
}

static int readCsvQuoted(const char **cursorPtr, char *out, int maxSize, int allowEmpty)
{
    const char *cursor = *cursorPtr;
    int len = 0, closedQuote = 0;

    if (*cursor++ != '"')
        return 0;

    while (*cursor != '\0')
    {
        if (*cursor == '"')
        {
            if (cursor[1] == '"')
            {
                if (len >= maxSize - 1)
                    return 0;
                out[len++] = '"';
                cursor += 2;
            }
            else
            {
                cursor++;
                closedQuote = 1;
                break;
            }
        }
        else
        {
            if (len >= maxSize - 1)
                return 0;
            out[len++] = *cursor++;
        }
    }
    if (!closedQuote || (!allowEmpty && len == 0))
        return 0;
    out[len] = '\0';
    *cursorPtr = cursor;
    return 1;
}

static int writeCsvQuoted(FILE *fp, const char *str)
{
    if (fputc('"', fp) == EOF)
        return 0;
    for (const char *c = str; *c != '\0'; c++)
    {
        if (*c == '"' && fputc('"', fp) == EOF)
            return 0;
        if (fputc(*c, fp) == EOF)
            return 0;
    }
    return fputc('"', fp) != EOF;
}

static int readSupplier(FILE *fp, Supplier *supplier)
{
    char line[384];
    const char *cursor;
    char *end;
    long value;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] != '\n' && !feof(fp))
        {
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF)
            {
            }
            return -1;
        }
        if (strncmp(line, "id,name,phone,", 14) == 0)
            continue;

        cursor = line;
        errno = 0;
        value = strtol(cursor, &end, 10);
        if (end == cursor || errno == ERANGE || value <= 0 || value > INT_MAX || *end != ',')
            return -1;
        supplier->id = (int)value;
        cursor = end + 1;

        if (!readCsvQuoted(&cursor, supplier->name, (int)sizeof(supplier->name), 0) || *cursor++ != ',')
            return -1;
        if (!readCsvQuoted(&cursor, supplier->phone, (int)sizeof(supplier->phone), 0) || *cursor++ != ',')
            return -1;
        if (!readCsvQuoted(&cursor, supplier->email, (int)sizeof(supplier->email), 1) || *cursor++ != ',')
            return -1;
        if (!readCsvQuoted(&cursor, supplier->address, (int)sizeof(supplier->address), 1))
            return -1;

        while (*cursor == '\r' || *cursor == '\n')
            cursor++;
        if (*cursor != '\0')
            return -1;
        return 1;
    }

    return ferror(fp) ? -1 : 0;
}

static int writeSuppliersHeader(FILE *fp)
{
    return fputs("id,name,phone,email,address\n", fp) >= 0;
}

static int writeSupplier(FILE *fp, const Supplier *supplier)
{
    if (fprintf(fp, "%d,", supplier->id) < 0)
        return 0;
    if (!writeCsvQuoted(fp, supplier->name) || fputc(',', fp) == EOF)
        return 0;
    if (!writeCsvQuoted(fp, supplier->phone) || fputc(',', fp) == EOF)
        return 0;
    if (!writeCsvQuoted(fp, supplier->email) || fputc(',', fp) == EOF)
        return 0;
    if (!writeCsvQuoted(fp, supplier->address) || fputc('\n', fp) == EOF)
        return 0;
    return 1;
}

static int findSupplierById(int id, Supplier *outSupplier)
{
    FILE *fp = fopen("suppliers.csv", "r");
    Supplier item;
    int readResult;

    if (fp == NULL)
        return (errno == ENOENT) ? 0 : -1;

    while ((readResult = readSupplier(fp, &item)) == 1)
    {
        if (item.id == id)
        {
            if (outSupplier != NULL)
                *outSupplier = item;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return (readResult < 0) ? -1 : 0;
}

static int rewriteSupplier(int id, const Supplier *replacement, int deleting)
{
    FILE *source = fopen("suppliers.csv", "r");
    FILE *temporary;
    Supplier supplier;
    int found = 0, result = 0, writeOk = 1;

    if (source == NULL)
        return -1;
    temporary = fopen("suppliers.tmp", "w");
    if (temporary == NULL)
    {
        fclose(source);
        return -2;
    }
    if (!writeSuppliersHeader(temporary))
        writeOk = 0;

    while (writeOk && (result = readSupplier(source, &supplier)) == 1)
    {
        if (supplier.id == id)
        {
            found = 1;
            if (!deleting && !writeSupplier(temporary, replacement))
                writeOk = 0;
        }
        else if (!writeSupplier(temporary, &supplier))
            writeOk = 0;
    }
    if (result < 0)
        writeOk = 0;
    if (fclose(source) != 0)
        writeOk = 0;
    if (fclose(temporary) != 0)
        writeOk = 0;

    if (!writeOk || !found)
    {
        remove("suppliers.tmp");
        return !writeOk ? -2 : -1;
    }
    if (!MoveFileExA("suppliers.tmp", "suppliers.csv",
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        remove("suppliers.tmp");
        return -2;
    }
    return 1;
}

static int containsIgnoreCase(const char *haystack, const char *needle)
{
    if (needle[0] == '\0')
        return 1;
    for (const char *h = haystack; *h != '\0'; h++)
    {
        const char *p = h;
        const char *q = needle;
        while (*p != '\0' && *q != '\0' &&
               tolower((unsigned char)*p) == tolower((unsigned char)*q))
        {
            p++;
            q++;
        }
        if (*q == '\0')
            return 1;
    }
    return 0;
}

static int findProductById(int id, Product *outProduct)
{
    FILE *fp = fopen("products.csv", "r");
    Product item;
    int readResult;

    if (fp == NULL)
        return (errno == ENOENT) ? 0 : -1;

    while ((readResult = readProduct(fp, &item)) == 1)
    {
        if (item.id == id)
        {
            if (outProduct != NULL)
                *outProduct = item;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return (readResult < 0) ? -1 : 0;
}

static int promptExistingSupplierId(int promptRow, int errorRow)
{
    char supBuf[32];

    while (1)
    {
        gotoxy(20, promptRow);
        printf("                                                                ");
        gotoxy(20, promptRow);
        printf("Supplier ID (0 to skip): ");
        readName(supBuf, sizeof(supBuf));

        if (supBuf[0] == '\0')
        {
            gotoxy(20, errorRow);
            printf("                                                                ");
            return 0;
        }

        char *end;
        long supVal;
        errno = 0;
        supVal = strtol(supBuf, &end, 10);
        if (end == supBuf || *end != '\0' || errno == ERANGE ||
            supVal < 0 || supVal > INT_MAX)
        {
            gotoxy(20, errorRow);
            printf("                                                                ");
            gotoxy(20, errorRow);
            printf("Invalid supplier ID. Enter a valid ID or 0 to skip.");
            continue;
        }

        if (supVal == 0)
        {
            gotoxy(20, errorRow);
            printf("                                                                ");
            return 0;
        }

        if (findSupplierById((int)supVal, NULL) > 0)
        {
            gotoxy(20, errorRow);
            printf("                                                                ");
            return (int)supVal;
        }

        gotoxy(20, errorRow);
        printf("                                                                ");
        gotoxy(20, errorRow);
        printf("Supplier ID not found. Enter a valid ID or 0 to skip.");
    }
}

static int productExists(FILE *fp, int id)
{
    Product product;
    rewind(fp);
    int result;
    while ((result = readProduct(fp, &product)) == 1)
        if (product.id == id)
            return 1;
    return result;
}

static int rewriteProduct(int id, const Product *replacement, int deleting)
{
    FILE *source = fopen("products.csv", "r");
    FILE *temporary;
    Product product;
    int found = 0, result = 0, writeOk = 1;

    if (source == NULL)
        return -1;
    temporary = fopen("products.tmp", "w");
    if (temporary == NULL)
    {
        fclose(source);
        return -2;
    }
    if (!writeProductsHeader(temporary))
        writeOk = 0;

    while (writeOk && (result = readProduct(source, &product)) == 1)
    {
        if (product.id == id)
        {
            found = 1;
            if (!deleting && !writeProduct(temporary, replacement))
                writeOk = 0;
        }
        else if (!writeProduct(temporary, &product))
            writeOk = 0;
    }
    if (result < 0)
        writeOk = 0;
    if (fclose(source) != 0)
        writeOk = 0;
    if (fclose(temporary) != 0)
        writeOk = 0;

    if (!writeOk || !found)
    {
        remove("products.tmp");
        return !writeOk ? -2 : -1;
    }
    if (!MoveFileExA("products.tmp", "products.csv",
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        remove("products.tmp");
        return -2;
    }
    return 1;
}

void addProduct(int isAdmin)
{
    FILE *fp;
    Product product;
    int id;
    long fileSize;

    system("cls");
    gotoxy(20, 3);
    printf("ADD PRODUCT");
    gotoxy(20, 6);
    printf("Product ID: ");
    if (scanf("%d", &id) != 1)
    {
        while (getchar() != '\n');
        gotoxy(20, 9);
        printf("Invalid product ID.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n');

    if (id <= 0)
    {
        gotoxy(20, 9);
        printf("Product ID must be positive.");
        getch();
        products(isAdmin);
        return;
    }

    fp = fopen("products.csv", "r");
    if (fp == NULL)
    {
        gotoxy(20, 9);
        if (errno != ENOENT)
        {
            printf("Unable to open products.csv.");
            getch();
            products(isAdmin);
            return;
        }
    }
    else
    {
        int exists = productExists(fp, id);
        fclose(fp);
        if (exists != 0)
        {
            gotoxy(20, 9);
            printf(exists > 0 ? "Product ID already exists." : "Invalid products.csv data.");
            getch();
            products(isAdmin);
            return;
        }
    }

    product.id = id;
    gotoxy(20, 8);
    printf("Product Name: ");
    readName(product.name, sizeof(product.name));
    if (product.name[0] == '\0')
    {
        gotoxy(20, 11);
        printf("Product name cannot be empty.");
        getch();
        products(isAdmin);
        return;
    }

    gotoxy(20, 10);
    printf("Quantity: ");
    if (scanf("%d", &product.quantity) != 1 || product.quantity < 0)
    {
        while (getchar() != '\n');
        gotoxy(20, 13);
        printf("Invalid quantity.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n');

    gotoxy(20, 12);
    printf("Purchase price: ");
    if (scanf("%f", &product.purchasePrice) != 1 ||
        !isfinite(product.purchasePrice) || product.purchasePrice <= 0.0f)
    {
        while (getchar() != '\n');
        gotoxy(20, 15);
        printf("Purchase price must be positive.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n');

    gotoxy(20, 14);
    printf("Selling price: ");
    if (scanf("%f", &product.sellingPrice) != 1 ||
        !isfinite(product.sellingPrice) || product.sellingPrice <= 0.0f)
    {
        while (getchar() != '\n');
        gotoxy(20, 16);
        printf("Selling price must be positive.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n') {}

    product.supplierId = promptExistingSupplierId(16, 18);

    fp = fopen("products.csv", "a+");
    if (fp == NULL)
    {
        gotoxy(20, 18);
        printf("Unable to open products.csv.");
        getch();
        products(isAdmin);
        return;
    }
    if (fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        gotoxy(20, 18);
        printf("Unable to save product to products.csv.");
        getch();
        products(isAdmin);
        return;
    }
    fileSize = ftell(fp);
    if (fileSize < 0 || (fileSize == 0 && !writeProductsHeader(fp)))
    {
        fclose(fp);
        gotoxy(20, 18);
        printf("Unable to save product to products.csv.");
        getch();
        products(isAdmin);
        return;
    }
    if (!writeProduct(fp, &product) || fflush(fp) != 0)
    {
        fclose(fp);
        gotoxy(20, 18);
        printf("Unable to save product to products.csv.");
        getch();
        products(isAdmin);
        return;
    }
    if (fclose(fp) != 0)
    {
        gotoxy(20, 18);
        printf("Unable to save product to products.csv.");
        getch();
        products(isAdmin);
        return;
    }

    gotoxy(20, 18);
    printf("Product added successfully.");
    getch();
    products(isAdmin);
}

void search(int isAdmin)
{ 
    FILE *fp;
     Product product;
     int choice, found = 0, sID;
     char sname[50];
     float minp, maxp;

    system("cls");
    gotoxy(20, 3);
     printf("---------SEARCH PRODUCTS--------");
    gotoxy(20, 6);
    printf("[1] Search By ID");
    gotoxy(20, 7);
    printf("[2] Search By Name");
    gotoxy(20, 8);
    printf("[3] Search By Maximum Price");
    gotoxy(20, 9);
    printf("[4] Search By Minimum Price");
    gotoxy(20, 10);
    printf("[5] Return To Menu");

    gotoxy(20, 11);
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        while (getchar() != '\n');
        gotoxy(20, 13);
        printf("Invalid choice.");
        getch();
        mainmenu(isAdmin);
        return;
    }
    while (getchar() != '\n');

    switch (choice)
    {
        case 1:
            gotoxy(20, 13);
            printf("Enter product ID: ");
            if (scanf("%d", &sID) != 1)
            {
                while (getchar() != '\n');
                gotoxy(20, 15);
                printf("Invalid product ID.");
                getch();
                mainmenu(isAdmin);

                return;
            }
            while (getchar() != '\n');
            break;

        case 2:
            gotoxy(20, 13);
            printf("Enter product name: ");
            readName(sname, sizeof(sname));
            if (sname[0] == '\0')
            {
                gotoxy(20, 15);
                printf("Product name cannot be empty.");
                getch();
                mainmenu(isAdmin);
                return;
            }
            break;

        case 3:
            gotoxy(20, 13);
            printf("Enter maximum price: ");
            if (scanf("%f", &maxp) != 1 || !isfinite(maxp) || maxp < 0)
            {
                while (getchar() != '\n');
                gotoxy(20, 15);
                printf("Invalid maximum price.");
                getch();
                mainmenu(isAdmin);
                return;
            }
            while (getchar() != '\n');
            break;

        case 4:
            gotoxy(20, 13);
            printf("Enter minimum price: ");
            if (scanf("%f", &minp) != 1 || !isfinite(minp) || minp < 0)
            {
                while (getchar() != '\n');
                gotoxy(20, 15);
                printf("Invalid minimum price.");
                getch();
                mainmenu(isAdmin);
                return;
            }
            while (getchar() != '\n');
            break;

        case 5:
            mainmenu(isAdmin);
            return;

        default:
            gotoxy(20, 13);
            printf("Invalid choice.");
            getch();
            mainmenu(isAdmin);
            return;
    }

    fp = fopen("products.csv", "r");
    if (fp == NULL)
    {
        gotoxy(20, 15);
        printf("No product records found.");
        getch();
        mainmenu(isAdmin);
        return;
    }

    system("cls");
    gotoxy(5, 2);
    printf("******************** SEARCH RESULTS ********************");
    gotoxy(5, 3);
    printf("%-8s %-22s %-10s %-10s %-10s %-8s", "ID", "PRODUCT NAME", "QUANTITY",
           "PURCHASE", "SELLING", "SUPPLIER");

    int row = 5, readResult;
    while ((readResult = readProduct(fp, &product)) == 1)
    {
        int matches = 0;

        switch (choice)
        {
            case 1:
                matches = (product.id == sID);
                break;
            case 2:
                matches = containsIgnoreCase(product.name, sname);
                break;
            case 3:
                matches = (product.sellingPrice <= maxp);
                break;
            case 4:
                matches = (product.sellingPrice >= minp);
                break;
        }

        if (matches)
        {
            char qtyStr[16], supStr[16];
            snprintf(qtyStr, sizeof(qtyStr), "%d%s",
                     product.quantity,
                     (product.quantity <= LOW_STOCK_THRESHOLD) ? " *" : "");
            if (product.supplierId > 0)
                snprintf(supStr, sizeof(supStr), "%d", product.supplierId);
            else
                snprintf(supStr, sizeof(supStr), "-");
            gotoxy(5, row++);
            printf("%-8d %-22s %-10s %-10.2f %-10.2f %-8s",
                   product.id, product.name, qtyStr,
                   product.purchasePrice, product.sellingPrice, supStr);
            found = 1;
        }
    }
    fclose(fp);

    if (readResult < 0)
    {
        gotoxy(5, row++);
        printf("Invalid products.csv data.");
    }
    else if (!found)
    {
        gotoxy(5, 5);
        printf("Product not found.");
    }
    else
    {
        gotoxy(5, ++row);
        printf("(* = low stock, <= %d)", LOW_STOCK_THRESHOLD);
    }

    gotoxy(5, row + 2);
    printf("Press any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}

void deleteProduct(int isAdmin)
{
    Product product;
    int id, lookup, result;
    int confirmation;

    system("cls");
    gotoxy(20, 3);
    printf("DELETE PRODUCT");
    gotoxy(20, 6);
    printf("Product ID: ");
    if (scanf("%d", &id) != 1 || id <= 0)
    {
        while (getchar() != '\n');
        gotoxy(20, 9);
        printf("Invalid product ID.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n');

    lookup = findProductById(id, &product);
    if (lookup <= 0)
    {
        gotoxy(20, 9);
        printf(lookup < 0 ? "Invalid products.csv data." : "Product ID not found.");
        getch();
        products(isAdmin);
        return;
    }

    gotoxy(20, 8);
    printf("Delete '%s' (ID: %d, Qty: %d)? (y/N): ",
           product.name, product.id, product.quantity);
    confirmation = getch();
    if (confirmation != 'y' && confirmation != 'Y')
    {
        gotoxy(20, 10);
        printf("Deletion cancelled.");
        getch();
        products(isAdmin);
        return;
    }

    result = rewriteProduct(id, NULL, 1);
    gotoxy(20, 10);
    if (result == 1)
        printf("Product deleted successfully.");
    else if (result == -1)
        printf("Product ID not found.");
    else
        printf("Unable to update products.csv.");
    getch();
    products(isAdmin);
}

void updateProduct(int isAdmin)
{
    Product product;
    int id, lookup, choice, result;

    system("cls");
    gotoxy(20, 3);
    printf("UPDATE PRODUCT");
    gotoxy(20, 6);
    printf("Product ID: ");
    if (scanf("%d", &id) != 1 || id <= 0)
    {
        while (getchar() != '\n');
        gotoxy(20, 9);
        printf("Invalid product ID.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n');

    lookup = findProductById(id, &product);
    if (lookup < 0)
    {
        gotoxy(20, 9);
        printf("Invalid products.csv data.");
        getch();
        products(isAdmin);
        return;
    }
    if (lookup == 0)
    {
        gotoxy(20, 9);
        printf("Product ID not found.");
        getch();
        products(isAdmin);
        return;
    }

    gotoxy(20, 8);
    printf("Current: %s | Qty: %d | Buy: %.2f | Sell: %.2f | SupID: %d",
           product.name, product.quantity,
           product.purchasePrice, product.sellingPrice, product.supplierId);
    gotoxy(20, 10);
    printf("[1] Name  [2] Qty  [3] Buy Price  [4] Sell Price  [5] Supplier ID");
    gotoxy(20, 12);
    printf("Field to update: ");
    choice = getch();
    putch(choice);
    switch (choice)
    {
        case '1':
            gotoxy(20, 14);
            printf("New product name: ");
            readName(product.name, sizeof(product.name));
            if (product.name[0] == '\0')
            {
                gotoxy(20, 16);
                printf("Product name cannot be empty.");
                getch();
                products(isAdmin);
                return;
            }
            break;
        case '2':
            gotoxy(20, 14);
            printf("New quantity: ");
            if (scanf("%d", &product.quantity) != 1 || product.quantity < 0)
            {
                while (getchar() != '\n');
                gotoxy(20, 16);
                printf("Quantity must be non-negative.");
                getch();
                products(isAdmin);
                return;
            }
            while (getchar() != '\n');
            break;
        case '3':
            gotoxy(20, 14);
            printf("New purchase price: ");
            if (scanf("%f", &product.purchasePrice) != 1 ||
                !isfinite(product.purchasePrice) || product.purchasePrice <= 0.0f)
            {
                while (getchar() != '\n');
                gotoxy(20, 16);
                printf("Purchase price must be positive.");
                getch();
                products(isAdmin);
                return;
            }
            while (getchar() != '\n');
            break;
        case '4':
            gotoxy(20, 14);
            printf("New selling price: ");
            if (scanf("%f", &product.sellingPrice) != 1 ||
                !isfinite(product.sellingPrice) || product.sellingPrice <= 0.0f)
            {
                while (getchar() != '\n');
                gotoxy(20, 16);
                printf("Selling price must be positive.");
                getch();
                products(isAdmin);
                return;
            }
            while (getchar() != '\n');
            break;
        case '5':
            product.supplierId = promptExistingSupplierId(14, 16);
            break;
        default:
            gotoxy(20, 16);
            printf("Invalid field choice.");
            getch();
            products(isAdmin);
            return;
    }

    result = rewriteProduct(id, &product, 0);
    gotoxy(20, 18);
    if (result == 1)
        printf("Product updated successfully.");
    else if (result == -1)
        printf("Product ID not found.");
    else
        printf("Unable to update products.csv.");
    getch();
    products(isAdmin);
}

void view(int isAdmin)
{
    FILE *fp;
    Product product;
    int row = 4;

    system("cls");
    gotoxy(5, 1);
    printf("******************** PRODUCT LIST ********************");
    gotoxy(5, 2);
    printf("%-8s %-22s %-10s %-10s %-10s %-8s", "ID", "PRODUCT NAME", "QUANTITY",
           "PURCHASE", "SELLING", "SUPPLIER");

    fp = fopen("products.csv", "r");
    if (fp == NULL)
    {
        gotoxy(5, 5);
        printf("No product records found.");
    }
    else
    {
        int readResult;
        while ((readResult = readProduct(fp, &product)) == 1)
        {
            char qtyStr[16], supStr[16];
            snprintf(qtyStr, sizeof(qtyStr), "%d%s",
                     product.quantity,
                     (product.quantity <= LOW_STOCK_THRESHOLD) ? " *" : "");
            if (product.supplierId > 0)
                snprintf(supStr, sizeof(supStr), "%d", product.supplierId);
            else
                snprintf(supStr, sizeof(supStr), "-");
            gotoxy(5, row++);
            printf("%-8d %-22s %-10s %-10.2f %-10.2f %-8s",
                   product.id, product.name, qtyStr,
                   product.purchasePrice, product.sellingPrice, supStr);
        }
        fclose(fp);
        if (readResult < 0)
        {
            gotoxy(5, row++);
            printf("Invalid products.csv data.");
        }
        if (row == 4)
        {
            gotoxy(5, 5);
            printf("No product records found.");
        }
        else
        {
            gotoxy(5, ++row);
            printf("(* = low stock, <= %d)", LOW_STOCK_THRESHOLD);
        }
    }

    gotoxy(5, row + 2);
    printf("Press any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}
void stockin(int isAdmin)
{
    FILE *fp;
    FILE *transactionFile;
    Product product;
    PurchaseTransaction transaction;
    PurchaseTransaction existingTransaction;
    int productId, stockQuantity, nextTransactionId = 1;
    time_t now;
    struct tm *timeInfo;

    system("cls");
    gotoxy(20, 3);
    printf("STOCK IN");
    gotoxy(20, 6);
    printf("Product ID: ");
    if (scanf("%d", &productId) != 1)
    {
        while (getchar() != '\n');
        gotoxy(20, 9);
        printf("Invalid product ID.");
        getch();
        mainmenu(isAdmin);
        return;
    }
    while (getchar() != '\n');

    fp = fopen("products.csv", "r");
    if (fp == NULL)
    {
        gotoxy(20, 9);
        printf("No product records found.");
        getch();
        mainmenu(isAdmin);
        return;
    }

    int readResult;
    while ((readResult = readProduct(fp, &product)) == 1)
    {
        if (product.id == productId)
        {
            gotoxy(20, 8);
            printf("Product: %s", product.name);
            gotoxy(20, 9);
            printf("Current quantity: %d", product.quantity);

            gotoxy(20, 11);
            printf("Stock-in quantity: ");
            if (scanf("%d", &stockQuantity) != 1 || stockQuantity <= 0)
            {
                while (getchar() != '\n');
                fclose(fp);
                gotoxy(20, 15);
                printf("Quantity must be a positive number.");
                getch();
                mainmenu(isAdmin);
                return;
            }
            while (getchar() != '\n');

            if (stockQuantity > INT_MAX - product.quantity)
            {
                fclose(fp);
                gotoxy(20, 15);
                printf("Quantity exceeds the maximum allowed value.");
                getch();
                mainmenu(isAdmin);
                return;
            }

            gotoxy(20, 13);
            printf("Supplier name: ");
            readName(transaction.supplier, sizeof(transaction.supplier));
            if (transaction.supplier[0] == '\0')
            {
                fclose(fp);
                gotoxy(20, 15);
                printf("Supplier name cannot be empty.");
                getch();
                mainmenu(isAdmin);
                return;
            }

            product.quantity += stockQuantity;
            fclose(fp);
            if (rewriteProduct(productId, &product, 0) != 1)
            {
                gotoxy(20, 15);
                printf("Unable to update product stock.");
                getch();
                mainmenu(isAdmin);
                return;
            }

            transactionFile = fopen("transactions.dat", "rb");
            if (transactionFile != NULL)
            {
                while (fread(&existingTransaction, sizeof(PurchaseTransaction), 1, transactionFile) == 1)
                {
                    if (existingTransaction.id >= nextTransactionId)
                        nextTransactionId = existingTransaction.id + 1;
                }
                fclose(transactionFile);
            }

            transaction.id = nextTransactionId;
            strncpy(transaction.type, "PURCHASE", sizeof(transaction.type) - 1);
            transaction.type[sizeof(transaction.type) - 1] = '\0';
            strncpy(transaction.productName, product.name, sizeof(transaction.productName) - 1);
            transaction.productName[sizeof(transaction.productName) - 1] = '\0';
            transaction.quantity = stockQuantity;

            now = time(NULL);
            timeInfo = localtime(&now);
            if (timeInfo != NULL)
                strftime(transaction.date, sizeof(transaction.date), "%Y-%m-%d %H:%M:%S", timeInfo);
            else
                transaction.date[0] = '\0';

            transactionFile = fopen("transactions.dat", "ab");
            if (transactionFile == NULL)
            {
                gotoxy(20, 15);
                printf("Stock updated, but transaction could not be saved.");
                getch();
                mainmenu(isAdmin);
                return;
            }
            fwrite(&transaction, sizeof(PurchaseTransaction), 1, transactionFile);
            fclose(transactionFile);

            gotoxy(20, 15);
            printf("Stock in completed successfully.");
            gotoxy(20, 16);
            printf("New quantity: %d", product.quantity);
            getch();
            mainmenu(isAdmin);
            return;
        }
    }

    fclose(fp);
    if (readResult < 0)
    {
        gotoxy(20, 9);
        printf("Invalid products.csv data.");
        getch();
        mainmenu(isAdmin);
        return;
    }
    gotoxy(20, 9);
    printf("Product ID not found.");
    gotoxy(20, 11);
    printf("[1] Add a new product");
    gotoxy(20, 12);
    printf("[2] Return to main menu");
    gotoxy(20, 14);
    printf("Enter your choice: ");

    switch (getch())
    {
        case '1':
            addProduct(isAdmin);
            break;
        case '2':
            mainmenu(isAdmin);
            break;
        default:
            gotoxy(20, 16);
            printf("Invalid choice.");
            getch();
            stockin(isAdmin);
            break;
    }
}
void stockout(int isAdmin)
{
    system("cls");
    printf("This is stockout");
    printf("\nPress any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}
void suppliers(int isAdmin)
{
    while (1)
    {
        system("cls");
        gotoxy(25, 3);
        printf("\xC9");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBB");

        gotoxy(25, 4);
        printf("\xBA          SUPPLIERS MENU          \xBA");

        gotoxy(25, 5);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");

        gotoxy(25, 8);
        printf("\xB3   [1]  Add Supplier               \xB3");
        gotoxy(25, 10);
        printf("\xB3   [2]  Update Supplier            \xB3");
        gotoxy(25, 12);
        printf("\xB3   [3]  Delete Supplier            \xB3");
        gotoxy(25, 14);
        printf("\xB3   [4]  View All Suppliers         \xB3");
        gotoxy(25, 16);
        printf("\xB3   [5]  Back to Main Menu          \xB3");
        gotoxy(25, 18);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");
        gotoxy(25, 20);
        printf("Enter your choice: ");

        switch (getch())
        {
            case '1':
                addSupplier(isAdmin);
                return;
            case '2':
                updateSupplier(isAdmin);
                return;
            case '3':
                deleteSupplier(isAdmin);
                return;
            case '4':
                viewSuppliers(isAdmin);
                return;
            case '5':
                mainmenu(isAdmin);
                return;
            default:
                gotoxy(25, 22);
                printf("\aWrong entry.");
                getch();
                break;
        }
    }
}

void addSupplier(int isAdmin)
{
    FILE *fp;
    Supplier supplier;
    int id, lookup;
    long fileSize;

    system("cls");
    gotoxy(20, 3);
    printf("ADD SUPPLIER");
    gotoxy(20, 6);
    printf("Supplier ID: ");
    if (scanf("%d", &id) != 1 || id <= 0)
    {
        while (getchar() != '\n') {}
        gotoxy(20, 9);
        printf("Invalid supplier ID.");
        getch();
        suppliers(isAdmin);
        return;
    }
    while (getchar() != '\n') {}

    lookup = findSupplierById(id, NULL);
    if (lookup != 0)
    {
        gotoxy(20, 9);
        printf(lookup > 0 ? "Supplier ID already exists." : "Invalid suppliers.csv data.");
        getch();
        suppliers(isAdmin);
        return;
    }

    supplier.id = id;
    gotoxy(20, 8);
    printf("Supplier Name: ");
    readName(supplier.name, sizeof(supplier.name));
    if (supplier.name[0] == '\0')
    {
        gotoxy(20, 10);
        printf("Supplier name cannot be empty.");
        getch();
        suppliers(isAdmin);
        return;
    }

    gotoxy(20, 10);
    printf("Phone: ");
    readName(supplier.phone, sizeof(supplier.phone));
    if (supplier.phone[0] == '\0')
    {
        gotoxy(20, 12);
        printf("Phone cannot be empty.");
        getch();
        suppliers(isAdmin);
        return;
    }

    gotoxy(20, 12);
    printf("Email (optional): ");
    readName(supplier.email, sizeof(supplier.email));

    gotoxy(20, 14);
    printf("Address (optional): ");
    readName(supplier.address, sizeof(supplier.address));

    fp = fopen("suppliers.csv", "a+");
    if (fp == NULL)
    {
        gotoxy(20, 17);
        printf("Unable to open suppliers.csv.");
        getch();
        suppliers(isAdmin);
        return;
    }
    if (fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        gotoxy(20, 17);
        printf("Unable to save supplier.");
        getch();
        suppliers(isAdmin);
        return;
    }
    fileSize = ftell(fp);
    if (fileSize < 0 || (fileSize == 0 && !writeSuppliersHeader(fp)))
    {
        fclose(fp);
        gotoxy(20, 17);
        printf("Unable to save supplier.");
        getch();
        suppliers(isAdmin);
        return;
    }
    if (!writeSupplier(fp, &supplier) || fflush(fp) != 0)
    {
        fclose(fp);
        gotoxy(20, 17);
        printf("Unable to save supplier.");
        getch();
        suppliers(isAdmin);
        return;
    }
    if (fclose(fp) != 0)
    {
        gotoxy(20, 17);
        printf("Unable to save supplier.");
        getch();
        suppliers(isAdmin);
        return;
    }

    gotoxy(20, 17);
    printf("Supplier added successfully.");
    getch();
    suppliers(isAdmin);
}

void updateSupplier(int isAdmin)
{
    Supplier supplier;
    int id, lookup, choice, result;

    system("cls");
    gotoxy(20, 3);
    printf("UPDATE SUPPLIER");
    gotoxy(20, 6);
    printf("Supplier ID: ");
    if (scanf("%d", &id) != 1 || id <= 0)
    {
        while (getchar() != '\n') {}
        gotoxy(20, 9);
        printf("Invalid supplier ID.");
        getch();
        suppliers(isAdmin);
        return;
    }
    while (getchar() != '\n') {}

    lookup = findSupplierById(id, &supplier);
    if (lookup <= 0)
    {
        gotoxy(20, 9);
        printf(lookup < 0 ? "Invalid suppliers.csv data." : "Supplier ID not found.");
        getch();
        suppliers(isAdmin);
        return;
    }

    gotoxy(20, 8);
    printf("Current: %s | %s | %s | %s",
           supplier.name, supplier.phone,
           supplier.email[0] ? supplier.email : "-",
           supplier.address[0] ? supplier.address : "-");
    gotoxy(20, 10);
    printf("[1] Name  [2] Phone  [3] Email  [4] Address");
    gotoxy(20, 12);
    printf("Field to update: ");
    choice = getch();
    putch(choice);

    switch (choice)
    {
        case '1':
            gotoxy(20, 14);
            printf("New name: ");
            readName(supplier.name, sizeof(supplier.name));
            if (supplier.name[0] == '\0')
            {
                gotoxy(20, 16);
                printf("Supplier name cannot be empty.");
                getch();
                suppliers(isAdmin);
                return;
            }
            break;
        case '2':
            gotoxy(20, 14);
            printf("New phone: ");
            readName(supplier.phone, sizeof(supplier.phone));
            if (supplier.phone[0] == '\0')
            {
                gotoxy(20, 16);
                printf("Phone cannot be empty.");
                getch();
                suppliers(isAdmin);
                return;
            }
            break;
        case '3':
            gotoxy(20, 14);
            printf("New email: ");
            readName(supplier.email, sizeof(supplier.email));
            break;
        case '4':
            gotoxy(20, 14);
            printf("New address: ");
            readName(supplier.address, sizeof(supplier.address));
            break;
        default:
            gotoxy(20, 16);
            printf("Invalid field choice.");
            getch();
            suppliers(isAdmin);
            return;
    }

    result = rewriteSupplier(id, &supplier, 0);
    gotoxy(20, 17);
    if (result == 1)
        printf("Supplier updated successfully.");
    else if (result == -1)
        printf("Supplier ID not found.");
    else
        printf("Unable to update suppliers.csv.");
    getch();
    suppliers(isAdmin);
}

void deleteSupplier(int isAdmin)
{
    Supplier supplier;
    int id, lookup, result, confirmation;

    system("cls");
    gotoxy(20, 3);
    printf("DELETE SUPPLIER");
    gotoxy(20, 6);
    printf("Supplier ID: ");
    if (scanf("%d", &id) != 1 || id <= 0)
    {
        while (getchar() != '\n') {}
        gotoxy(20, 9);
        printf("Invalid supplier ID.");
        getch();
        suppliers(isAdmin);
        return;
    }
    while (getchar() != '\n') {}

    lookup = findSupplierById(id, &supplier);
    if (lookup <= 0)
    {
        gotoxy(20, 9);
        printf(lookup < 0 ? "Invalid suppliers.csv data." : "Supplier ID not found.");
        getch();
        suppliers(isAdmin);
        return;
    }

    gotoxy(20, 8);
    printf("Delete '%s' (ID: %d)? (y/N): ", supplier.name, supplier.id);
    confirmation = getch();
    if (confirmation != 'y' && confirmation != 'Y')
    {
        gotoxy(20, 10);
        printf("Deletion cancelled.");
        getch();
        suppliers(isAdmin);
        return;
    }

    result = rewriteSupplier(id, NULL, 1);
    gotoxy(20, 10);
    if (result == 1)
        printf("Supplier deleted successfully.");
    else if (result == -1)
        printf("Supplier ID not found.");
    else
        printf("Unable to update suppliers.csv.");
    getch();
    suppliers(isAdmin);
}

void viewSuppliers(int isAdmin)
{
    FILE *fp;
    Supplier supplier;
    int row = 4;

    system("cls");
    gotoxy(3, 1);
    printf("******************** SUPPLIER LIST ********************");
    gotoxy(3, 2);
    printf("%-6s %-20s %-14s %-22s %-20s",
           "ID", "NAME", "PHONE", "EMAIL", "ADDRESS");

    fp = fopen("suppliers.csv", "r");
    if (fp == NULL)
    {
        gotoxy(3, 5);
        printf("No supplier records found.");
    }
    else
    {
        int readResult;
        while ((readResult = readSupplier(fp, &supplier)) == 1)
        {
            gotoxy(3, row++);
            printf("%-6d %-20s %-14s %-22s %-20s",
                   supplier.id, supplier.name, supplier.phone,
                   supplier.email[0] ? supplier.email : "-",
                   supplier.address[0] ? supplier.address : "-");
        }
        fclose(fp);
        if (readResult < 0)
        {
            gotoxy(3, row++);
            printf("Invalid suppliers.csv data.");
        }
        if (row == 4)
        {
            gotoxy(3, 5);
            printf("No supplier records found.");
        }
    }

    gotoxy(3, row + 2);
    printf("Press any key to return to suppliers menu...");
    getch();
    suppliers(isAdmin);
}
static int loadTransactions(PurchaseTransaction **outList, int *outCount)
{
    FILE *fp = fopen("transactions.dat", "rb");
    PurchaseTransaction item;
    PurchaseTransaction *list = NULL;
    int count = 0, capacity = 0;

    *outList = NULL;
    *outCount = 0;

    if (fp == NULL)
        return (errno == ENOENT) ? 0 : -1;

    while (fread(&item, sizeof(PurchaseTransaction), 1, fp) == 1)
    {
        if (count == capacity)
        {
            int newCap = (capacity == 0) ? 16 : capacity * 2;
            PurchaseTransaction *tmp = realloc(list, (size_t)newCap * sizeof(PurchaseTransaction));
            if (tmp == NULL)
            {
                free(list);
                fclose(fp);
                return -1;
            }
            list = tmp;
            capacity = newCap;
        }
        list[count++] = item;
    }

    if (ferror(fp))
    {
        free(list);
        fclose(fp);
        return -1;
    }
    fclose(fp);
    *outList = list;
    *outCount = count;
    return 1;
}

static void displayTransactionsList(const PurchaseTransaction *list, int count,
                                    const char *filterType, int maxRows,
                                    const char *title)
{
    int row = 4;
    int shown = 0;

    system("cls");
    gotoxy(3, 1);
    printf("******************** %s ********************", title);
    gotoxy(3, 2);
    printf("%-6s %-10s %-20s %-18s %-6s %-19s",
           "ID", "TYPE", "PRODUCT", "SUPPLIER/NOTE", "QTY", "DATE/TIME");

    for (int i = count - 1; i >= 0; i--)
    {
        if (filterType != NULL && strcmp(list[i].type, filterType) != 0)
            continue;
        if (maxRows > 0 && shown >= maxRows)
            break;

        gotoxy(3, row++);
        printf("%-6d %-10s %-20.20s %-18.18s %-6d %-19s",
               list[i].id, list[i].type, list[i].productName,
               list[i].supplier[0] ? list[i].supplier : "-",
               list[i].quantity,
               list[i].date[0] ? list[i].date : "-");
        shown++;
    }

    if (shown == 0)
    {
        gotoxy(3, 5);
        printf("No records found.");
        row = 6;
    }

    gotoxy(3, row + 2);
}

void transactions(int isAdmin)
{
    while (1)
    {
        system("cls");
        gotoxy(25, 3);
        printf("\xC9");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBB");

        gotoxy(25, 4);
        printf("\xBA        TRANSACTIONS MENU         \xBA");

        gotoxy(25, 5);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");

        gotoxy(25, 8);
        printf("\xB3   [1]  View All Transactions      \xB3");
        gotoxy(25, 10);
        printf("\xB3   [2]  View Purchases Only        \xB3");
        gotoxy(25, 12);
        printf("\xB3   [3]  View Sales Only            \xB3");
        gotoxy(25, 14);
        printf("\xB3   [4]  Back to Main Menu          \xB3");
        gotoxy(25, 16);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");
        gotoxy(25, 18);
        printf("Enter your choice: ");

        switch (getch())
        {
            case '1':
                viewTransactions(isAdmin, NULL);
                return;
            case '2':
                viewTransactions(isAdmin, "PURCHASE");
                return;
            case '3':
                viewTransactions(isAdmin, "SALE");
                return;
            case '4':
                mainmenu(isAdmin);
                return;
            default:
                gotoxy(25, 20);
                printf("\aWrong entry.");
                getch();
                break;
        }
    }
}

void viewTransactions(int isAdmin, const char *filterType)
{
    PurchaseTransaction *list = NULL;
    int count = 0;
    int status = loadTransactions(&list, &count);

    if (status < 0)
    {
        system("cls");
        gotoxy(5, 5);
        printf("Unable to read transactions.dat.");
        gotoxy(5, 7);
    }
    else
    {
        const char *title = (filterType == NULL) ? "TRANSACTION HISTORY" :
                            (strcmp(filterType, "PURCHASE") == 0 ? "PURCHASE TRANSACTIONS" : "SALE TRANSACTIONS");
        displayTransactionsList(list, count, filterType, 0, title);
    }

    free(list);
    printf("Press any key to return to transactions menu...");
    getch();
    transactions(isAdmin);
}

void reports(int isAdmin)
{
    while (1)
    {
        system("cls");
        gotoxy(25, 3);
        printf("\xC9");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBB");

        gotoxy(25, 4);
        printf("\xBA           REPORTS MENU           \xBA");

        gotoxy(25, 5);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");

        gotoxy(25, 8);
        printf("\xB3   [1]  Total Stock Value          \xB3");
        gotoxy(25, 10);
        printf("\xB3   [2]  Low-Stock Items            \xB3");
        gotoxy(25, 12);
        printf("\xB3   [3]  Recent Transactions        \xB3");
        gotoxy(25, 14);
        printf("\xB3   [4]  Back to Main Menu          \xB3");
        gotoxy(25, 16);
        printf("\xC8");
        for (int i = 0; i < 35; i++) printf("\xCD");
        printf("\xBC");
        gotoxy(25, 18);
        printf("Enter your choice: ");

        switch (getch())
        {
            case '1':
                reportStockValue(isAdmin);
                return;
            case '2':
                reportLowStock(isAdmin);
                return;
            case '3':
                reportRecentTransactions(isAdmin);
                return;
            case '4':
                mainmenu(isAdmin);
                return;
            default:
                gotoxy(25, 20);
                printf("\aWrong entry.");
                getch();
                break;
        }
    }
}

void reportStockValue(int isAdmin)
{
    FILE *fp;
    Product product;
    int productCount = 0;
    long long totalUnits = 0;
    double totalPurchaseValue = 0.0;
    double totalSellingValue = 0.0;
    int readResult = 0;

    system("cls");
    gotoxy(15, 3);
    printf("******************** TOTAL STOCK VALUE REPORT ********************");

    fp = fopen("products.csv", "r");
    if (fp == NULL)
    {
        gotoxy(15, 6);
        printf("No records found.");
    }
    else
    {
        while ((readResult = readProduct(fp, &product)) == 1)
        {
            productCount++;
            totalUnits += product.quantity;
            totalPurchaseValue += (double)product.quantity * (double)product.purchasePrice;
            totalSellingValue += (double)product.quantity * (double)product.sellingPrice;
        }
        fclose(fp);

        if (readResult < 0)
        {
            gotoxy(15, 6);
            printf("Invalid products.csv data.");
        }
        else if (productCount == 0)
        {
            gotoxy(15, 6);
            printf("No records found.");
        }
        else
        {
            gotoxy(15, 6);
            printf("Total Distinct Products : %d", productCount);
            gotoxy(15, 8);
            printf("Total Stock Units       : %lld", totalUnits);
            gotoxy(15, 10);
            printf("Total Purchase Value    : %.2f", totalPurchaseValue);
            gotoxy(15, 12);
            printf("Total Retail Value      : %.2f", totalSellingValue);
            gotoxy(15, 14);
            printf("Potential Gross Margin  : %.2f", totalSellingValue - totalPurchaseValue);
        }
    }

    gotoxy(15, 17);
    printf("Press any key to return to reports menu...");
    getch();
    reports(isAdmin);
}

void reportLowStock(int isAdmin)
{
    FILE *fp;
    Product product;
    char buf[32];
    int threshold = LOW_STOCK_THRESHOLD;
    int row = 5, count = 0;

    system("cls");
    gotoxy(5, 2);
    printf("LOW-STOCK REPORT");
    gotoxy(5, 4);
    printf("Enter threshold (Enter for default %d): ", LOW_STOCK_THRESHOLD);
    readName(buf, sizeof(buf));
    if (buf[0] != '\0')
    {
        char *end;
        long val;
        errno = 0;
        val = strtol(buf, &end, 10);
        if (end == buf || *end != '\0' || errno == ERANGE || val < 0 || val > INT_MAX)
        {
            gotoxy(5, 6);
            printf("Invalid threshold.");
            getch();
            reports(isAdmin);
            return;
        }
        threshold = (int)val;
    }

    system("cls");
    gotoxy(5, 1);
    printf("******************** LOW-STOCK ITEMS (<= %d) ********************", threshold);
    gotoxy(5, 2);
    printf("%-8s %-22s %-10s %-10s %-10s %-8s",
           "ID", "PRODUCT NAME", "QUANTITY", "PURCHASE", "SELLING", "SUPPLIER");

    fp = fopen("products.csv", "r");
    if (fp == NULL)
    {
        gotoxy(5, 5);
        printf("No records found.");
    }
    else
    {
        int readResult;
        while ((readResult = readProduct(fp, &product)) == 1)
        {
            if (product.quantity <= threshold)
            {
                char qtyStr[16], supStr[16];
                snprintf(qtyStr, sizeof(qtyStr), "%d *", product.quantity);
                if (product.supplierId > 0)
                    snprintf(supStr, sizeof(supStr), "%d", product.supplierId);
                else
                    snprintf(supStr, sizeof(supStr), "-");
                gotoxy(5, row++);
                printf("%-8d %-22s %-10s %-10.2f %-10.2f %-8s",
                       product.id, product.name, qtyStr,
                       product.purchasePrice, product.sellingPrice, supStr);
                count++;
            }
        }
        fclose(fp);

        if (readResult < 0)
        {
            gotoxy(5, row++);
            printf("Invalid products.csv data.");
        }
        else if (count == 0)
        {
            gotoxy(5, 5);
            printf("No low-stock items found.");
            row = 6;
        }
    }

    gotoxy(5, row + 2);
    printf("Press any key to return to reports menu...");
    getch();
    reports(isAdmin);
}

void reportRecentTransactions(int isAdmin)
{
    PurchaseTransaction *list = NULL;
    char buf[32];
    int limit = 10;
    int count = 0, status;

    system("cls");
    gotoxy(5, 2);
    printf("RECENT TRANSACTIONS REPORT");
    gotoxy(5, 4);
    printf("Number of recent transactions (Enter for default 10): ");
    readName(buf, sizeof(buf));
    if (buf[0] != '\0')
    {
        char *end;
        long val;
        errno = 0;
        val = strtol(buf, &end, 10);
        if (end == buf || *end != '\0' || errno == ERANGE || val <= 0 || val > INT_MAX)
        {
            gotoxy(5, 6);
            printf("Invalid number.");
            getch();
            reports(isAdmin);
            return;
        }
        limit = (int)val;
    }

    status = loadTransactions(&list, &count);
    if (status < 0)
    {
        system("cls");
        gotoxy(5, 5);
        printf("Unable to read transactions.dat.");
        gotoxy(5, 7);
    }
    else
    {
        displayTransactionsList(list, count, NULL, limit, "RECENT TRANSACTIONS");
    }

    free(list);
    printf("Press any key to return to reports menu...");
    getch();
    reports(isAdmin);
}
