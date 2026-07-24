#include <stdio.h>
#include <string.h>

#include "technician.h"
#include "file.h"
#include "encryption.h"
#include "validation.h"
#include "service.h"
#include "session.h"

void generateTechnicianID(char id[])
{
    FILE *fp;
    char line[300];
    int count = 0;

    fp = fopen("technicians.csv", "r");

    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp))
        {
            count++;
        }

        fclose(fp);
    }

    sprintf(id, "T%03d", count + 1);
}

void technicianRegistration()
{
    User tech;

    generateTechnicianID(tech.id);

    printf("\n===== Technician Registration =====\n");

    printf("Enter Name: ");
    scanf(" %49[^\n]", tech.name);

    printf("Enter Phone: ");
    scanf("%19s", tech.phone);

    printf("Enter Date of Birth (DD-MM-YYYY): ");
    scanf("%19s", tech.dob);

    while (1)
    {
        printf("Enter Username: ");
        scanf("%29s", tech.username);

        if (!usernameExists("Technician", tech.username))
            break;

        printf("\nUsername already exists!\n");
    }

    while (1)
    {
        printf("Password: ");
        scanf("%29s", tech.password);

        if (isValidPassword(tech.password))
            break;

        printf("\nPlease enter a stronger password.\n\n");
    }

    encrypt(tech.username);
    encrypt(tech.password);

    FILE *fp = fopen("technicians.csv", "a");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp,
            "%s,%s,%s,%s,%s,%s\n",
            tech.id,
            tech.name,
            tech.phone,
            tech.dob,
            tech.username,
            tech.password);

    fclose(fp);

    printf("\nTechnician Registered Successfully!\n");
}

void technicianDashboard()
{
    int choice;

    while (1)
    {
        printf("\n==============================\n");
        printf("   TECHNICIAN DASHBOARD\n");
        printf("==============================\n");
        printf("Welcome, %s\n", currentUser.name);
        printf("Technician ID : %s\n", currentUser.id);

        printf("1. View Assigned Jobs\n");
        printf("2. Complete Service\n");
        printf("3. Logout\n");

        printf("\nEnter Choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            viewAssignedJobs();
            break;

        case 2:
            completeService();
            break;

        case 3:
            return;

        default:
            printf("\nInvalid Choice.\n");
        }
    }
}

int technicianExists(char technicianID[])
{
    FILE *fp;

    User technician;

    char line[300];
    char *token;

    fp = fopen("technicians.csv", "r");

    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(technician.id, token);

        if (strcmp(technician.id, technicianID) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}