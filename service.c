#include <stdio.h>
#include <string.h>

#include "service.h"
#include "file.h"
#include "session.h"
#include "technician.h"

void generateServiceID(char id[])
{
    FILE *fp;
    char line[300];
    int count = 0;

    fp = fopen("services.csv", "r");

    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp))
        {
            count++;
        }

        fclose(fp);
    }

    sprintf(id, "S%03d", count + 1);
}

void customerRequestService()
{
    Service service;

    FILE *fp;

    generateServiceID(service.serviceID);

    printf("\n========== REQUEST SERVICE ==========\n");

    strcpy(service.customerID, currentUser.id);
    strcpy(service.customerName, currentUser.name);

    printf("Customer : %s\n", currentUser.name);
    printf("Customer ID : %s\n", currentUser.id);

    printf("Vehicle Name : ");
    scanf(" %49[^\n]", service.vehicle);

    printf("Problem Description : ");
    scanf(" %199[^\n]", service.problem);

    strcpy(service.status, "Pending");
    strcpy(service.technicianID, "Not Assigned");

    fp = fopen("services.csv", "a");

    if (fp == NULL)
    {
        printf("Error opening services.csv\n");
        return;
    }

    fprintf(fp,
            "%s,%s,%s,%s,%s,%s,%s\n",
            service.serviceID,
            service.customerID,
            service.customerName,
            service.vehicle,
            service.problem,
            service.status,
            service.technicianID);

    fclose(fp);

    printf("\nService Request Submitted Successfully!\n");
}

void viewMyRequests()
{
    FILE *fp;
    Service service;
    char line[500];
    char *token;

    printf("\nCustomer : %s\n", currentUser.name);
    printf("Customer ID : %s\n", currentUser.id);

    fp = fopen("services.csv", "r");

    if (fp == NULL)
    {
        printf("\nNo service requests found.\n");
        return;
    }

    printf("\n========================================\n");
    printf("        MY SERVICE REQUESTS\n");
    printf("========================================\n");

    int found = 0;

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(service.serviceID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerName, token);

        token = strtok(NULL, ",");
        strcpy(service.vehicle, token);

        token = strtok(NULL, ",");
        strcpy(service.problem, token);

        token = strtok(NULL, ",");
        strcpy(service.status, token);

        token = strtok(NULL, ",\n");
        strcpy(service.technicianID, token);

        if (strcmp(service.customerID, currentUser.id) == 0)
        {
            found = 1;

            printf("\nService ID : %s\n", service.serviceID);
            printf("Vehicle    : %s\n", service.vehicle);
            printf("Problem    : %s\n", service.problem);
            printf("Status     : %s\n", service.status);
            printf("Technician : %s\n", service.technicianID);

            printf("---------------------------------------\n");
        }
    }

    if (!found)
    {
        printf("\nNo requests found.\n");
    }

    fclose(fp);
}

void viewAllRequests()
{
    FILE *fp;

    Service service;

    char line[500];
    char *token;

    fp = fopen("services.csv", "r");

    if (fp == NULL)
    {
        printf("\nNo service requests found.\n");
        return;
    }

    printf("\n=============================================\n");
    printf("        ALL SERVICE REQUESTS\n");
    printf("=============================================\n");

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(service.serviceID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerName, token);

        token = strtok(NULL, ",");
        strcpy(service.vehicle, token);

        token = strtok(NULL, ",");
        strcpy(service.problem, token);

        token = strtok(NULL, ",");
        strcpy(service.status, token);

        token = strtok(NULL, ",\n");
        strcpy(service.technicianID, token);

        printf("\nService ID : %s\n", service.serviceID);
        printf("Customer ID: %s\n", service.customerID);
        printf("Customer   : %s\n", service.customerName);
        printf("Vehicle    : %s\n", service.vehicle);
        printf("Problem    : %s\n", service.problem);
        printf("Status     : %s\n", service.status);
        printf("Technician : %s\n", service.technicianID);

        printf("---------------------------------------------\n");
    }

    fclose(fp);
}

void assignTechnician()
{
    FILE *fp;
    FILE *temp;

    Service service;

    char line[500];
    char *token;

    char serviceID[20];
    char technicianID[20];

    int found = 0;

    printf("\n========== ASSIGN TECHNICIAN ==========\n");

    printf("Enter Service ID : ");
    scanf("%19s", serviceID);

    printf("Enter Technician ID : ");
    scanf("%19s", technicianID);

    if (!technicianExists(technicianID))
    {
        printf("\nTechnician ID not found!\n");
        printf("Assignment Cancelled.\n");
        return;
    }

    fp = fopen("services.csv", "r");

    if (fp == NULL)
    {
        printf("Cannot open services.csv\n");
        return;
    }

    temp = fopen("temp.csv", "w");

    if (temp == NULL)
    {
        fclose(fp);
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(service.serviceID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerName, token);

        token = strtok(NULL, ",");
        strcpy(service.vehicle, token);

        token = strtok(NULL, ",");
        strcpy(service.problem, token);

        token = strtok(NULL, ",");
        strcpy(service.status, token);

        token = strtok(NULL, ",\n");
        strcpy(service.technicianID, token);

        if (strcmp(service.serviceID, serviceID) == 0)
        {
            found = 1;

            if (strcmp(service.status, "Completed") == 0)
            {
                printf("\nThis service has already been completed.\n");
            }
            else if (strcmp(service.status, "Assigned") == 0)
            {
                printf("\nThis service is already assigned to Technician %s.\n",
                       service.technicianID);
            }
            else
            {
                strcpy(service.status, "Assigned");
                strcpy(service.technicianID, technicianID);

                printf("\nTechnician Assigned Successfully!\n");
            }
        }

        fprintf(temp,
                "%s,%s,%s,%s,%s,%s,%s\n",
                service.serviceID,
                service.customerID,
                service.customerName,
                service.vehicle,
                service.problem,
                service.status,
                service.technicianID);
    }

    fclose(fp);
    fclose(temp);

    remove("services.csv");
    rename("temp.csv", "services.csv");

    if (!found)
    {
        printf("\nService ID not found.\n");
    }
}

void viewAssignedJobs()
{
    FILE *fp;
    Service service;
    char line[500];
    char *token;

    int found = 0;

    printf("\nTechnician : %s\n", currentUser.name);
    printf("Technician ID : %s\n", currentUser.id);

    fp = fopen("services.csv", "r");

    if (fp == NULL)
    {
        printf("\nNo service requests found.\n");
        return;
    }

    printf("\n========== ASSIGNED JOBS ==========\n");

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(service.serviceID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerName, token);

        token = strtok(NULL, ",");
        strcpy(service.vehicle, token);

        token = strtok(NULL, ",");
        strcpy(service.problem, token);

        token = strtok(NULL, ",");
        strcpy(service.status, token);

        token = strtok(NULL, ",\n");
        strcpy(service.technicianID, token);

        if (strcmp(service.technicianID, currentUser.id) == 0)
        {
            found = 1;

            printf("\nService ID : %s\n", service.serviceID);
            printf("Customer   : %s\n", service.customerName);
            printf("Vehicle    : %s\n", service.vehicle);
            printf("Problem    : %s\n", service.problem);
            printf("Status     : %s\n", service.status);

            printf("---------------------------------------\n");
        }
    }

    if (!found)
    {
        printf("\nNo assigned jobs.\n");
    }

    fclose(fp);
}

void completeService()
{
    FILE *fp;
    FILE *temp;

    Service service;

    char serviceID[20];

    char line[500];
    char *token;

    int found = 0;

    printf("\n========== COMPLETE SERVICE ==========\n");

    printf("Enter Service ID : ");
    scanf("%19s", serviceID);

    fp = fopen("services.csv", "r");

    if (fp == NULL)
    {
        printf("Cannot open services.csv\n");
        return;
    }

    temp = fopen("temp.csv", "w");

    if (temp == NULL)
    {
        fclose(fp);
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(service.serviceID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerID, token);

        token = strtok(NULL, ",");
        strcpy(service.customerName, token);

        token = strtok(NULL, ",");
        strcpy(service.vehicle, token);

        token = strtok(NULL, ",");
        strcpy(service.problem, token);

        token = strtok(NULL, ",");
        strcpy(service.status, token);

        token = strtok(NULL, ",\n");
        strcpy(service.technicianID, token);

        if (strcmp(service.serviceID, serviceID) == 0)
        {
            found = 1;

            if (strcmp(service.status, "Pending") == 0)
            {
                printf("\nThis service has not been assigned yet.\n");
            }
            else if (strcmp(service.status, "Completed") == 0)
            {
                printf("\nThis service is already completed.\n");
            }
            else if (strcmp(service.technicianID, currentUser.id) != 0)
            {
                printf("\nThis service is assigned to Technician %s.\n",
                       service.technicianID);
                printf("You are not allowed to complete it.\n");
            }
            else
            {
                strcpy(service.status, "Completed");

                printf("\nService Completed Successfully!\n");
            }
        }

        fprintf(temp,
                "%s,%s,%s,%s,%s,%s,%s\n",
                service.serviceID,
                service.customerID,
                service.customerName,
                service.vehicle,
                service.problem,
                service.status,
                service.technicianID);
    }

    fclose(fp);
    fclose(temp);

    remove("services.csv");
    rename("temp.csv", "services.csv");

    if (!found)
    {
        printf("\nService ID not found.\n");
    }
}