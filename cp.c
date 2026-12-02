#include <windows.h>
#include<stdio.h>
#include<time.h>
#include<conio.h>
#include<string.h>


int Password(void);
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


int main()
{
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
    printf("This is products");
    printf("\nPress any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}
void view(int isAdmin)
{
    system("cls");
    printf("This is view");
    printf("\nPress any key to return to the main menu...");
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
    printf("This is stockin");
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
