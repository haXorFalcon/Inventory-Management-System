#include <windows.h>
#include<stdio.h>
#include<time.h>
#include<conio.h>
#include<string.h>
#include<stdlib.h>
#include<limits.h>


int Password(void);
void migrateOldProducts(void);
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
void transactions(int isAdmin);
void reports(int isAdmin);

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
    int quantity;
    float price;
} Product;

typedef struct
{
    int id;
    char name[50];
    int quantity;
} OldProduct;

typedef struct
{
    int id;
    char type[12];
    char productName[50];
    char supplier[50];
    int quantity;
    char date[30];
} PurchaseTransaction;

char adminUsername[] = "admin";
char adminPassword[] = "1234";
char userPassword[] = "user123";

void migrateOldProducts(void)
{
    FILE *oldFile;
    FILE *newFile;
    OldProduct oldProduct;
    Product product;
    long fileSize;

    oldFile = fopen("products.dat", "rb");
    if (oldFile == NULL)
        return;

    fseek(oldFile, 0, SEEK_END);
    fileSize = ftell(oldFile);
    rewind(oldFile);

    if (fileSize > 0 &&
        fileSize % (long)sizeof(OldProduct) == 0 &&
        fileSize % (long)sizeof(Product) != 0)
    {
        newFile = fopen("products.migrated", "wb");
        if (newFile != NULL)
        {
            while (fread(&oldProduct, sizeof(OldProduct), 1, oldFile) == 1)
            {
                product.id = oldProduct.id;
                strncpy(product.name, oldProduct.name, sizeof(product.name) - 1);
                product.name[sizeof(product.name) - 1] = '\0';
                product.quantity = oldProduct.quantity;
                product.price = 0.0f;
                fwrite(&product, sizeof(Product), 1, newFile);
            }
            fclose(newFile);
            fclose(oldFile);
            remove("products.dat");
            rename("products.migrated", "products.dat");
            return;
        }
    }

    fclose(oldFile);
}


int main()
{
      migrateOldProducts();
      int isAdmin = Password();

      if (isAdmin >= 0)
      {
          mainmenu(isAdmin);
      }
   return 0;

}

 
void mainmenu(int isAdmin)
{
    system("cls");
    system("COLOR 07");
    int i;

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

    gotoxy(25, 11);
    printf("\xB3   [1]  Products                   \xB3");

    gotoxy(25, 13);
    printf("\xB3   [2]  View Products              \xB3");

    gotoxy(25, 15);
    printf("\xB3   [3]  Search Products            \xB3");

    gotoxy(25, 17);
    printf("\xB3   [4]  Stock In                   \xB3");

    gotoxy(25, 19);
    printf("\xB3   [5]  Stock Out                  \xB3");

    gotoxy(25, 21);
    printf("\xB3   [6]  Suppliers                  \xB3");

    gotoxy(25, 23);
    printf("\xB3   [7]  Transactions               \xB3");

    gotoxy(25, 25);
    printf("\xB3   [8]  Reports                    \xB3");

    gotoxy(25, 27);
    printf("\xB3   [9]  Close Application          \xB3");

    gotoxy(25, 29);
    printf("\xC8");
    for(int i = 0; i < 35; i++) printf("\xCD");
    printf("\xBC");

    gotoxy(25, 31);
    printf("  Enter your choice: ");


    switch(getch())
    {
        case '1':
        if (isAdmin)
            products(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
        break;
    case '2':
        view(isAdmin);
        break;
        case '3':
        if (isAdmin)
            search(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
        break;
    case '4':
        if (isAdmin)
            stockin(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
        break;
        case '5':
        if (isAdmin)
            stockout(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
        break;
        case '6':
        if (isAdmin)
            suppliers(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
        break;
        case '7':
        if (isAdmin)
            transactions(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
        break;
        case '8':
        if (isAdmin)
            reports(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
        break;
        case '9':
        {
        system("cls");
        gotoxy(16,3);
        printf("Thanks for using the Program..");
        gotoxy(10,7);
        exit(0);
        }
        default:
        {
        gotoxy(18,34);
        printf("\033[31mWrong Entry!!Please re-entered correct option\033[0m");
        if(getch())
        mainmenu(isAdmin);
        }

    }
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
       gotoxy(10,4);
       printf("******************** Login Protected ********************");
       gotoxy(15,7);
       printf("Enter Username: ");
       scanf("%29s", username);
       while (getchar() != '\n')
       {
       }
       gotoxy(15,9);
       printf("Enter Password: ");

       {
           int i = 0;
           int ch;
           while ((ch = getch()) != 13 && i < (int)sizeof(password) - 1)
           {
               if (ch == 8)
               {
                   if (i > 0)
                   {
                       i--;
                       printf("\b \b");
                   }
               }
               else
               {
                   password[i++] = (char)ch;
                   putch('*');
               }
           }
           password[i] = '\0';
       }

       if (strcmp(username, adminUsername) == 0 &&
           strcmp(password, adminPassword) == 0)
       {
           return 1;
       }
       if (strcmp(username, "user") == 0 &&
           strcmp(password, userPassword) == 0)
       {
           return 0;
       }

       gotoxy(15,12);
       printf("\aInvalid username or password.");
       if (attempt < 3)
       {
           printf(" Attempts remaining: %d", 3 - attempt);
           getch();
       }
   }

   system("cls");
   gotoxy(15,7);
   printf("Three failed attempts. Exiting application.");
   getch();
   return -1;
}
void products(int isAdmin)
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
            addProduct(isAdmin);
            break;
        case '2':
            deleteProduct(isAdmin);
            break;
        case '3':
            updateProduct(isAdmin);
            break;
        case '4':
            mainmenu(isAdmin);
            break;
        default:
            gotoxy(25, 20);
            printf("\aWrong entry.");
            getch();
            products(isAdmin);
    }
}

void readName(char *name, int size)
{
    fgets(name, size, stdin);
    name[strcspn(name, "\r\n")] = '\0';
}

static int productExists(FILE *fp, int id)
{
    Product product;
    rewind(fp);
    while (fread(&product, sizeof(Product), 1, fp) == 1)
        if (product.id == id)
            return 1;
    return 0;
}

void addProduct(int isAdmin)
{
    FILE *fp;
    Product product;
    int id;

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

    fp = fopen("products.dat", "rb+");
    if (fp == NULL)
        fp = fopen("products.dat", "wb+");
    if (fp == NULL)
    {
        gotoxy(20, 9);
        printf("Unable to open products.dat.");
        getch();
        products(isAdmin);
        return;
    }

    if (productExists(fp, id))
    {
        fclose(fp);
        gotoxy(20, 9);
        printf("Product ID already exists.");
        getch();
        products(isAdmin);
        return;
    }

    gotoxy(20, 8);
    printf("Product Name: ");
    readName(product.name, sizeof(product.name));
    if (product.name[0] == '\0')
    {
        fclose(fp);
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
        fclose(fp);
        gotoxy(20, 13);
        printf("Invalid quantity.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n');

    gotoxy(20, 12);
    printf("Price: ");
    if (scanf("%f", &product.price) != 1 || product.price < 0)
    {
        while (getchar() != '\n');
        fclose(fp);
        gotoxy(20, 15);
        printf("Invalid price.");
        getch();
        products(isAdmin);
        return;
    }
    while (getchar() != '\n');

    product.id = id;
    fseek(fp, 0, SEEK_END);
    fwrite(&product, sizeof(Product), 1, fp);
    fclose(fp);

    gotoxy(20, 13);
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
    gotoxy(20,10);
    printf("5. Return To Menu");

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
            if (scanf("%f", &maxp) != 1 || maxp < 0)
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
            if (scanf("%f", &minp) != 1 || minp < 0)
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
        system("cls");
        getch();
        mainmenu(isAdmin);

        default:
            gotoxy(20, 13);
            printf("Invalid choice.");
            getch();
            mainmenu(isAdmin);
            return;
    }

    fp = fopen("products.dat", "rb");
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
    printf("%-10s%-20s%-12s%-12s", "ID", "PRODUCT NAME", "QUANTITY", "PRICE");

    int row = 5;
    rewind(fp);
    while (fread(&product, sizeof(Product), 1, fp) == 1)
    {
        int matches = 0;

        switch (choice)
        {
            case 1:
                matches = (product.id == sID);
                break;
            case 2:
                matches = (strstr(product.name, sname) != NULL);
                break;
            case 3:
                matches = (product.price <= maxp);
                break;
            case 4:
                matches = (product.price >= minp);
                break;
        }

        if (matches)
        {
            gotoxy(5, row++);
            printf("%-10d %-20s %-12d %-12.2f",
                   product.id, product.name, product.quantity, product.price);
            found = 1;
        }
    }
    fclose(fp);

    if (!found)
    {
        gotoxy(5, 5);
        printf("No matching products found.");
    }

    gotoxy(5, row + 2);
    printf("Press any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}

void deleteProduct(int isAdmin)
{
    FILE *fp, *temp;
    Product product;
    int id, found = 0;

    system("cls");
    gotoxy(20, 3);
    printf("DELETE PRODUCT");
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

    fp = fopen("products.dat", "rb");
    if (fp == NULL)
    {
        gotoxy(20, 9);
        printf("No product records found.");
        getch();
        products(isAdmin);
        return;
    }

    temp = fopen("products.tmp", "wb");
    if (temp == NULL)
    {
        fclose(fp);
        gotoxy(20, 9);
        printf("Unable to update products.dat.");
        getch();
        products(isAdmin);
        return;
    }

    while (fread(&product, sizeof(Product), 1, fp) == 1)
    {
        if (product.id == id)
            found = 1;
        else
            fwrite(&product, sizeof(Product), 1, temp);
    }
    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove("products.tmp");
        gotoxy(20, 9);
        printf("Product ID not found.");
    }
    else
    {
        remove("products.dat");
        rename("products.tmp", "products.dat");
        gotoxy(20, 9);
        printf("Product deleted successfully.");
    }
    getch();
    products(isAdmin);
}

void updateProduct(int isAdmin)
{
    FILE *fp;
    Product product;
    int id, found = 0;

    system("cls");
    gotoxy(20, 3);
    printf("UPDATE PRODUCT");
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

    fp = fopen("products.dat", "rb+");
    if (fp == NULL)
    {
        gotoxy(20, 9);
        printf("No product records found.");
        getch();
        products(isAdmin);
        return;
    }

    rewind(fp);
    while (fread(&product, sizeof(Product), 1, fp) == 1)
    {
        if (product.id == id)
        {
            found = 1;
            gotoxy(20, 8);
            printf("New Product Name: ");
            readName(product.name, sizeof(product.name));
            if (product.name[0] == '\0')
            {
                fclose(fp);
                gotoxy(20, 12);
                printf("Product name cannot be empty.");
                getch();
                products(isAdmin);
                return;
            }

            gotoxy(20, 10);
            printf("New Quantity: ");
            if (scanf("%d", &product.quantity) != 1 || product.quantity < 0)
            {
                while (getchar() != '\n');
                fclose(fp);
                gotoxy(20, 13);
                printf("Invalid quantity.");
                getch();
                products(isAdmin);
                return;
            }
            while (getchar() != '\n');

            gotoxy(20, 12);
            printf("New Price: ");
            if (scanf("%f", &product.price) != 1 || product.price < 0)
            {
                while (getchar() != '\n');
                fclose(fp);
                gotoxy(20, 15);
                printf("Invalid price.");
                getch();
                products(isAdmin);
                return;
            }
            while (getchar() != '\n');

            fseek(fp, -(long)sizeof(Product), SEEK_CUR);
            fwrite(&product, sizeof(Product), 1, fp);
            break;
        }
    }
    fclose(fp);

    gotoxy(20, 13);
    if (found)
        printf("Product updated successfully.");
    else
        printf("Product ID not found.");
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
    printf("%-10s%-20s%-10s%-12s", "ID", " PRODUCT NAME", "  QUANTITY", "   PRICE");

    fp = fopen("products.dat", "rb");
    if (fp == NULL)
    {
        gotoxy(5, 5);
        printf("No product records found.");
    }
    else
    {
        while (fread(&product, sizeof(Product), 1, fp) == 1)
        {
            if (product.id > 0)
            {
                gotoxy(5, row++);
                printf("%-10d %-20s %-10d %-12.2f",
                       product.id, product.name, product.quantity, product.price);
            }
        }
        fclose(fp);
        if (row == 4)
        {
            gotoxy(5, 5);
            printf("No product records found.");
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
    int productId, stockQuantity, found = 0, nextTransactionId = 1;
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

    fp = fopen("products.dat", "rb+");
    if (fp == NULL)
    {
        gotoxy(20, 9);
        printf("No product records found.");
        getch();
        mainmenu(isAdmin);
        return;
    }

    rewind(fp);
    while (fread(&product, sizeof(Product), 1, fp) == 1)
    {
        if (product.id == productId)
        {
            found = 1;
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
            fseek(fp, -(long)sizeof(Product), SEEK_CUR);
            if (fwrite(&product, sizeof(Product), 1, fp) != 1)
            {
                fclose(fp);
                gotoxy(20, 15);
                printf("Unable to update product stock.");
                getch();
                mainmenu(isAdmin);
                return;
            }
            fclose(fp);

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
    system("cls");
    printf("This is suppliers");
    printf("\nPress any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}
void transactions(int isAdmin)
{
    system("cls");
    printf("This is transactions");
    printf("\nPress any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}
void reports(int isAdmin)
{
    system("cls");
    printf("This is reports");
    printf("\nPress any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}
