#include <stdio.h>
#include <stdlib.h>

#include "menu.h"
#include "customer.h"
#include "auth.h"
#include "file.h"

void mainMenu()
{
    int choice;

    while (1)
    {
        printf("\n=====================================\n");
        printf(" Garage Service Management System\n");
        printf("=====================================\n");

        printf("1. Customer Registration\n");
        printf("2. Login\n");
        printf("3. Exit\n");

        printf("\nEnter Choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            customerRegistration();
            break;

        case 2:
            loginMenu();
            break;

        case 3:
            printf("\nThank You.\n");
            exit(0);

        default:
            printf("\nInvalid Choice.\n");
        }
    }
}

void loginMenu()
{
    int choice;

    printf("\n========== LOGIN ==========\n");

    printf("1. Admin\n");
    printf("2. Technician\n");
    printf("3. Customer\n");
    printf("4. Back\n");

    printf("\nEnter Choice : ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        login("Admin");
        break;

    case 2:
        login("Technician");
        break;

    case 3:
        login("Customer");
        break;

    case 4:
        return;

    default:
        printf("\nInvalid Choice.\n");
    }
}