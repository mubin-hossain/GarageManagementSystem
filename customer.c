#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "customer.h"
#include "encryption.h"
#include "validation.h"
#include "service.h"
#include "file.h"
#include "session.h"

void generateCustomerID(char id[])
{
    FILE *fp;
    char line[300];
    int count = 0;

    fp = fopen("customers.csv", "r");

    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp))
        {
            count++;
        }

        fclose(fp);
    }

    sprintf(id, "C%03d", count + 1);
}

void customerRegistration()
{
    User customer;

    generateCustomerID(customer.id);

    printf("\n===== Customer Registration =====\n");

    printf("Enter Name: ");
    scanf(" %49[^\n]", customer.name);

    printf("Enter Phone: ");
    scanf("%19s", customer.phone);

    printf("Enter Date of Birth (DD-MM-YYYY): ");
    scanf("%19s", customer.dob);

    while (1)
    {
        printf("Enter Username: ");
        scanf("%29s", customer.username);

        if (!usernameExists("Customer", customer.username))
            break;

        printf("\nUsername already exists!\n");
        printf("Please choose another username.\n\n");
    }

    while (1)
    {
        printf("Password: ");
        scanf("%29s", customer.password);

        if (isValidPassword(customer.password))
            break;

        printf("\nPlease enter a stronger password.\n\n");
    }

    FILE *fp;

    encrypt(customer.username);
    encrypt(customer.password);

    fp = fopen("customers.csv", "a");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp,
            "%s,%s,%s,%s,%s,%s\n",
            customer.id,
            customer.name,
            customer.phone,
            customer.dob,
            customer.username,
            customer.password);

    fclose(fp);

    printf("\nCustomer Registered Successfully!\n");
}

void customerDashboard()
{
    int choice;

    while (1)
    {
        printf("\n==============================\n");
        printf("    CUSTOMER DASHBOARD\n");
        printf("==============================\n");
        printf("Welcome, %s\n", currentUser.name);
        printf("Customer ID : %s\n", currentUser.id);

        printf("1. Book Service\n");
        printf("2. View My Bookings\n");
        printf("3. Logout\n");

        printf("\nEnter Choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            customerRequestService();
            break;

        case 2:
            viewMyRequests();
            break;

        case 3:
            return;

        default:
            printf("\nInvalid Choice.\n");
        }
    }
}