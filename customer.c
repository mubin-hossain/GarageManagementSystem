#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "customer.h"
#include "encryption.h"
#include "validation.h"

void generateCustomerID(char id[])
{
    FILE *fp;
    char line[300];
    int count = 0;

    fp = fopen("users.csv", "r");

    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp))
        {
            if (strncmp(line, "Customer", 8) == 0)
            {
                count++;
            }
        }

        fclose(fp);
    }

    sprintf(id, "C%03d", count + 1);
}

void customerRegistration()
{
    User customer;

    strcpy(customer.role, "Customer");
    generateCustomerID(customer.id);

    printf("\n===== Customer Registration =====\n");

    printf("Enter Name: ");
    scanf(" %49[^\n]", customer.name);

    printf("Enter Phone: ");
    scanf("%19s", customer.phone);

    printf("Enter Date of Birth (DD-MM-YYYY): ");
    scanf("%19s", customer.dob);

    printf("Enter Username: ");
    scanf("%29s", customer.username);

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

    fp = fopen("users.csv", "a");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "%s,%s,%s,%s,%s,%s,%s\n",
            customer.role,
            customer.id,
            customer.name,
            customer.phone,
            customer.dob,
            customer.username,
            customer.password);

    fclose(fp);

    printf("\nCustomer Registered Successfully!\n");
}
