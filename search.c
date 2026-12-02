void search(int isAdmin)
{
    FILE *fp;
    Product product;
    int choice, found = 0, searchId;
    float minPrice, maxPrice;
    char searchName[50];

    system("cls");
    gotoxy(20, 3);
    printf("SEARCH PRODUCTS");
    gotoxy(20, 6);
    printf("[1] Search by ID");
    gotoxy(20, 8);
    printf("[2] Search by name");
    gotoxy(20, 10);
    printf("[3] Filter by price range");
    gotoxy(20, 12);
    printf("[4] Return to main menu");
    gotoxy(20, 15);
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        while (getchar() != '\n');
        gotoxy(20, 17);
        printf("Invalid choice.");
        getch();
        search(isAdmin);
        return;
    }
    while (getchar() != '\n');

    switch (choice)
    {
        case 1:
            gotoxy(20, 17);
            printf("Product ID: ");
            if (scanf("%d", &searchId) != 1)
            {
                while (getchar() != '\n');
                gotoxy(20, 19);
                printf("Invalid product ID.");
                getch();
                search(isAdmin);
                return;
            }
            while (getchar() != '\n');
            break;
        case 2:
            gotoxy(20, 17);
            printf("Product name: ");
            readName(searchName, sizeof(searchName));
            if (searchName[0] == '\0')
            {
                gotoxy(20, 19);
                printf("Product name cannot be empty.");
                getch();
                search(isAdmin);
                return;
            }
            break;
        case 3:
            gotoxy(20, 17);
            printf("Minimum price: ");
            if (scanf("%f", &minPrice) != 1 || !(minPrice >= 0.0f))
            {
                while (getchar() != '\n');
                gotoxy(20, 21);
                printf("Invalid minimum price.");
                getch();
                search(isAdmin);
                return;
            }
            while (getchar() != '\n');

            gotoxy(20, 19);
            printf("Maximum price: ");
            if (scanf("%f", &maxPrice) != 1 || !(maxPrice >= minPrice))
            {
                while (getchar() != '\n');
                gotoxy(20, 21);
                printf("Maximum price must be at least the minimum price.");
                getch();
                search(isAdmin);
                return;
            }
            while (getchar() != '\n');
            break;
        case 4:
            mainmenu(isAdmin);
            return;
        default:
            gotoxy(20, 17);
            printf("Invalid choice.");
            getch();
            search(isAdmin);
            return;
    }

    fp = fopen("products.dat", "rb");
    if (fp == NULL)
    {
        gotoxy(20, 21);
        printf("No product records found.");
        getch();
        mainmenu(isAdmin);
        return;
    }

    system("cls");
    gotoxy(5, 1);
    printf("******************** SEARCH RESULTS ********************");
    gotoxy(5, 2);
    printf("%-10s%-20s%-10s%-12s", "ID", "PRODUCT NAME", "QUANTITY", "PRICE");

    while (fread(&product, sizeof(Product), 1, fp) == 1)
    {
        int matches = 0;
        if (product.id <= 0)
            continue;

        switch (choice)
        {
            case 1:
                matches = product.id == searchId;
                break;
            case 2:
            {
                const char *name = product.name;
                const char *query = searchName;

                while (*name && *query)
                {
                    const char *namePart = name;
                    const char *queryPart = query;
                    while (*namePart && *queryPart &&
                           tolower((unsigned char)*namePart) == tolower((unsigned char)*queryPart))
                    {
                        namePart++;
                        queryPart++;
                    }
                    if (*queryPart == '\0')
                    {
                        matches = 1;
                        break;
                    }
                    name++;
                }
                break;
            }
            case 3:
                matches = product.price >= minPrice && product.price <= maxPrice;
                break;
        }

        if (matches)
        {
            gotoxy(5, 4 + found);
            printf("%-10d%-20s%-10d%-12.2f",
                   product.id, product.name, product.quantity, product.price);
            found++;
        }
    }
    fclose(fp);

    if (!found)
    {
        gotoxy(5, 5);
        printf("No matching products found.");
    }
    gotoxy(5, found ? 6 + found : 7);
    printf("Press any key to return to the main menu...");
    getch();
    mainmenu(isAdmin);
}