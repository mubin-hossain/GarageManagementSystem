#include <stdio.h>
#include <string.h>

#include "admin.h"
#include "technician.h"
#include "customer.h"
#include "file.h"
#include "service.h"
#include "session.h"

void adminDashboard()
{
    int choice;

    while (1)
    {
        printf("\n==============================\n");
        printf("      ADMIN DASHBOARD\n");
        printf("==============================\n");
        printf("Welcome, %s\n", currentUser.name);

        printf("1. Register Technician\n");
        printf("2. View Customers\n");
        printf("3. View Technicians\n");
        printf("4. View Service Requests\n");
        printf("5. Assign Technician\n");
        printf("6. Logout\n");

        printf("\nEnter Choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            technicianRegistration();
            break;

        case 2:
            viewCustomers();
            break;

        case 3:
            viewTechnicians();
            break;

        case 4:
            viewAllRequests();
            break;

        case 5:
            assignTechnician();
            break;

        case 6:
            return;

        default:
            printf("\nInvalid Choice.\n");
        }
    }
}

void viewCustomers()
{
    FILE *fp;

    User customer;

    char line[300];
    char *token;

    fp = fopen("customers.csv", "r");

    if (fp == NULL)
    {
        printf("\nNo customers found.\n");
        return;
    }

    printf("\n===============================================================\n");
    printf("%-8s %-20s %-15s %-15s\n",
           "ID", "Name", "Phone", "DOB");
    printf("===============================================================\n");

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(customer.id, token);

        token = strtok(NULL, ",");
        strcpy(customer.name, token);

        token = strtok(NULL, ",");
        strcpy(customer.phone, token);

        token = strtok(NULL, ",");
        strcpy(customer.dob, token);

        printf("%-8s %-20s %-15s %-15s\n",
               customer.id,
               customer.name,
               customer.phone,
               customer.dob);
    }

    fclose(fp);
}

void viewTechnicians()
{
    FILE *fp;

    User tech;

    char line[300];
    char *token;

    fp = fopen("technicians.csv", "r");

    if (fp == NULL)
    {
        printf("\nNo technicians found.\n");
        return;
    }

    printf("\n===============================================================\n");
    printf("%-8s %-20s %-15s %-15s\n",
           "ID", "Name", "Phone", "DOB");
    printf("===============================================================\n");

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(tech.id, token);

        token = strtok(NULL, ",");
        strcpy(tech.name, token);

        token = strtok(NULL, ",");
        strcpy(tech.phone, token);

        token = strtok(NULL, ",");
        strcpy(tech.dob, token);

        printf("%-8s %-20s %-15s %-15s\n",
               tech.id,
               tech.name,
               tech.phone,
               tech.dob);
    }

    fclose(fp);
}