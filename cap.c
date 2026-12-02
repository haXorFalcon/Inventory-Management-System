// capstone pr
#include <windows.h>
#include<stdio.h>
#include<time.h>
#include<conio.h>
#include<string.h>


int Password(void);
void loadProducts(void);
void saveProducts(void);
void mainmenu(int isAdmin);
void products(int isAdmin);
void view(int isAdmin);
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

char adminUsername[] = "admin";
char adminPassword[] = "12345678";
char userPassword[] = "user123";

#define MAX_PRODUCTS 100
#define PRODUCTS_FILE "products.dat"

typedef struct
{
    int id;
    char name[50];
    float price;
    int quantity;
} Product;

Product productsList[MAX_PRODUCTS];
int productCount = 0;

void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

void loadProducts(void)
{
    FILE *file = fopen(PRODUCTS_FILE, "rb");
    if (file == NULL)
    {
        productCount = 0;
        return;
    }

    productCount = (int)fread(productsList, sizeof(Product), MAX_PRODUCTS, file);
    fclose(file);
}

void saveProducts(void)
{
    FILE *file = fopen(PRODUCTS_FILE, "wb");
    if (file == NULL)
    {
        printf("\nError: Could not save products.");
        return;
    }

    fwrite(productsList, sizeof(Product), productCount, file);
    fclose(file);
}


 int main()
{
      loadProducts();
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
    system("COLOR FB");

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
    printf("\xB3   [2]  Search Products            \xB3");

    gotoxy(25, 15);
    printf("\xB3   [3]  Stock In                   \xB3");

    gotoxy(25, 17);
    printf("\xB3   [4]  Stock Out                  \xB3");

    gotoxy(25, 19);
    printf("\xB3   [5]  Suppliers                  \xB3");

    gotoxy(25, 21);
    printf("\xB3   [6]  Transactions               \xB3");

    gotoxy(25, 23);
    printf("\xB3   [7]  Reports                    \xB3");

    gotoxy(25, 25);
    printf("\xB3   [8]  Close Application          \xB3");

    gotoxy(25, 27);
    printf("\xC8");
    for(int i = 0; i < 35; i++) printf("\xCD");
    printf("\xBC");

    gotoxy(25, 29);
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
        if (isAdmin)
            view(isAdmin);
        else
        {
            gotoxy(10,27);
            printf("\aAccess denied. Admin privileges required.");
            getch();
            mainmenu(isAdmin);
        }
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
    printf("PRODUCTS Operations");
    gotoxy(10, 5);
    printf("[1] Add Product");
    gotoxy(10, 6);
    printf("[2] View Products");
    gotoxy(10, 7);
    printf("[3] Back to Main Menu");
    gotoxy(10, 9);
    printf("Enter your choice: ");

    switch (getch())
    {
        case '1':
        {
            int i;
            Product newProduct;

            if (productCount == MAX_PRODUCTS)
            {
                system("cls");
                printf("Product list is full.");
                printf("\nPress any key to continue...");
                getch();
                products(isAdmin);
                return;
            }

            system("cls");
            printf("ADD PRODUCT\n\n");

            do
            {
                printf("Product ID: ");
                scanf("%d", &newProduct.id);
                clearInputBuffer();

                for (i = 0; i < productCount; i++)
                {
                    if (productsList[i].id == newProduct.id)
                    {
                        printf("This product ID already exists.\n");
                        break;
                    }
                }
            } while (i < productCount);

            printf("Product Name: ");
            fgets(newProduct.name, sizeof(newProduct.name), stdin);
            newProduct.name[strcspn(newProduct.name, "\n")] = '\0';

            printf("Price: ");
            scanf("%f", &newProduct.price);
            clearInputBuffer();

            printf("Quantity: ");
            scanf("%d", &newProduct.quantity);
            clearInputBuffer();

            if (newProduct.price < 0 || newProduct.quantity < 0 ||
                strlen(newProduct.name) == 0)
            {
                printf("\nInvalid product details.");
            }
            else
            {
                productsList[productCount++] = newProduct;
                saveProducts();
                printf("\nProduct added successfully.");
            }

            printf("\nPress any key to continue...");
            getch();
            products(isAdmin);
            break;
        }
        case '2':
            view(isAdmin);
            break;
        case '3':
            mainmenu(isAdmin);
            break;
        default:
            products(isAdmin);
            break;
    }
}
void view(int isAdmin)
{
    int i;

    system("cls");
    printf("************************VIEW PRODUCTS***********************\n\n");
    printf("ID\tNAME\tPRICE\tQUANTITY\n");
    printf("------------------------------------------------------------\n");

    if (productCount == 0)
    {
        printf("No products available.\n");
    }
    else
    {
        for (i = 0; i < productCount; i++)
        {
            printf("%d\t%s\t%.2f\t%d\n",
                   productsList[i].id,
                   productsList[i].name,
                   productsList[i].price,
                   productsList[i].quantity);
        }
    }

    printf("\nPress any key to return...");
    getch();
    mainmenu(isAdmin);
}
void search(int isAdmin)
{
    system("cls");
    printf("This is search");
    printf("\nPress any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}
void stockin(int isAdmin)       
{
    system("cls");
    printf("Add To Your Inventory:\n");
    
    getch();
    mainmenu(isAdmin);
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