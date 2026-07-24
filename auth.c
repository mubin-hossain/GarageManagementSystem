#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "encryption.h"
#include "auth.h"
#include "validation.h"
#include "admin.h"
#include "technician.h"
#include "customer.h"
#include "file.h"
#include "session.h"

int verifyUser(char role[], char username[], char password[])
{
    FILE *fp;
    char line[300];
    char *token;

    char fileID[20];
    char fileName[50];
    char filePhone[20];
    char fileDOB[20];
    char fileUsername[30];
    char filePassword[30];

    if (strcmp(role, "Admin") == 0)
        fp = fopen("admins.csv", "r");
    else if (strcmp(role, "Technician") == 0)
        fp = fopen("technicians.csv", "r");
    else
        fp = fopen("customers.csv", "r");

    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(fileID, token);

        token = strtok(NULL, ",");
        strcpy(fileName, token);

        token = strtok(NULL, ",");
        strcpy(filePhone, token);

        token = strtok(NULL, ",");
        strcpy(fileDOB, token);

        token = strtok(NULL, ",");
        strcpy(fileUsername, token);

        token = strtok(NULL, ",\n");
        strcpy(filePassword, token);

        decrypt(fileUsername);
        decrypt(filePassword);

        if (strcmp(fileUsername, username) == 0 &&
            strcmp(filePassword, password) == 0)
        {
            strcpy(currentUser.id, fileID);
            strcpy(currentUser.name, fileName);
            strcpy(currentUser.role, role);
            strcpy(currentUser.username, username);

            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void forgotPassword(char role[])
{
    char username[30];
    char dob[20];

    printf("\n========== Forgot Password ==========\n");

    printf("Enter Username : ");
    scanf("%29s", username);

    printf("Enter Date of Birth (DD-MM-YYYY): ");
    scanf("%19s", dob);

    resetPassword(role, username, dob);
}

void resetPassword(char role[], char username[], char dob[])
{
    char newPassword[30];
    char confirmPassword[30];

    while (1)
    {
        printf("\nEnter New Password : ");
        scanf("%29s", newPassword);

        if (isValidPassword(newPassword))
            break;

        printf("Please try again.\n\n");
    }

    printf("Confirm Password : ");
    scanf("%29s", confirmPassword);

    if (strcmp(newPassword, confirmPassword) != 0)
    {
        printf("\nPasswords do not match!\n");
        return;
    }

    if (updatePassword(role, username, dob, newPassword))
    {
        printf("\nPassword Changed Successfully!\n");
        printf("Please login again with your new password.\n");
    }
    else
    {
        printf("\nUsername or Date of Birth is incorrect.\n");
    }
}

int updatePassword(char role[], char username[], char dob[], char newPassword[])
{
    FILE *fp;
    FILE *temp;

    char inputFile[30];
    char tempFile[30];

    char line[300];
    char *token;

    char fileID[20];
    char fileName[50];
    char filePhone[20];
    char fileDOB[20];
    char fileUsername[30];
    char filePassword[30];

    int updated = 0;

    if (strcmp(role, "Admin") == 0)
    {
        strcpy(inputFile, "admins.csv");
        strcpy(tempFile, "temp_admin.csv");
    }
    else if (strcmp(role, "Technician") == 0)
    {
        strcpy(inputFile, "technicians.csv");
        strcpy(tempFile, "temp_technician.csv");
    }
    else
    {
        strcpy(inputFile, "customers.csv");
        strcpy(tempFile, "temp_customer.csv");
    }

    fp = fopen(inputFile, "r");

    if (fp == NULL)
        return 0;

    temp = fopen(tempFile, "w");

    if (temp == NULL)
    {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp))
    {
        token = strtok(line, ",");
        strcpy(fileID, token);

        token = strtok(NULL, ",");
        strcpy(fileName, token);

        token = strtok(NULL, ",");
        strcpy(filePhone, token);

        token = strtok(NULL, ",");
        strcpy(fileDOB, token);

        token = strtok(NULL, ",");
        strcpy(fileUsername, token);

        token = strtok(NULL, ",\n");
        strcpy(filePassword, token);

        decrypt(fileUsername);
        decrypt(filePassword);

        if (strcmp(fileUsername, username) == 0 &&
            strcmp(fileDOB, dob) == 0)
        {
            strcpy(filePassword, newPassword);
            updated = 1;
        }

        encrypt(fileUsername);
        encrypt(filePassword);

        fprintf(temp,
                "%s,%s,%s,%s,%s,%s\n",
                fileID,
                fileName,
                filePhone,
                fileDOB,
                fileUsername,
                filePassword);
    }

    fclose(fp);
    fclose(temp);

    remove(inputFile);
    rename(tempFile, inputFile);

    return updated;
}

void login(char role[])
{
    int attempts = 0;
    FILE *fp;

    char line[300];

    char *token;

    char fileID[20];
    char fileName[50];
    char filePhone[20];
    char fileDOB[20];
    char fileUsername[30];
    char filePassword[30];

    char username[30];
    char password[30];

    int found = 0;

    while (attempts < 3)
    {
        found = 0;

        printf("\n========== %s Login ==========\n", role);

        printf("Username : ");
        scanf("%29s", username);

        printf("Password : ");
        scanf("%29s", password);

        found = verifyUser(role, username, password);

        if (found)
        {
            printf("\nLogin Successful!\n");

            if (strcmp(role, "Admin") == 0)
            {
                adminDashboard();
            }
            else if (strcmp(role, "Technician") == 0)
            {
                technicianDashboard();
            }
            else if (strcmp(role, "Customer") == 0)
            {
                customerDashboard();
            }

            return;
        }

        attempts++;

        printf("\nInvalid Username or Password!\n");
        printf("Remaining Attempts : %d\n", 3 - attempts);
    }

    int choice;

    printf("\n=================================\n");
    printf("Maximum Login Attempts Reached\n");
    printf("=================================\n");

    printf("1. Forgot Password\n");
    printf("2. Try Again\n");

    printf("\nEnter Choice : ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        forgotPassword(role);
        break;

    case 2:
        return;

    default:
        printf("Invalid Choice\n");
    }
}