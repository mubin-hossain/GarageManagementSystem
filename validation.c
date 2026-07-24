#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "validation.h"
#include "encryption.h"

int isValidPassword(char password[])
{
    int length = strlen(password);

    int hasUpper = 0;
    int hasLower = 0;
    int hasDigit = 0;
    int hasSpecial = 0;

    if (length < 8)
    {
        printf("\nPassword must be at least 8 characters long.\n");
        return 0;
    }

    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]))
            hasUpper = 1;

        else if (islower(password[i]))
            hasLower = 1;

        else if (isdigit(password[i]))
            hasDigit = 1;

        else
            hasSpecial = 1;
    }

    if (!hasUpper)
    {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }

    if (!hasLower)
    {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }

    if (!hasDigit)
    {
        printf("Password must contain at least one number.\n");
        return 0;
    }

    if (!hasSpecial)
    {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    return 1;
}

int usernameExists(char role[], char username[])
{
    FILE *fp;

    char filename[30];

    char line[300];
    char *token;

    char fileUsername[30];

    if (strcmp(role, "Admin") == 0)
        strcpy(filename, "admins.csv");
    else if (strcmp(role, "Technician") == 0)
        strcpy(filename, "technicians.csv");
    else
        strcpy(filename, "customers.csv");

    fp = fopen(filename, "r");

    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp))
    {
        strtok(line, ","); // ID
        strtok(NULL, ","); // Name
        strtok(NULL, ","); // Phone
        strtok(NULL, ","); // DOB

        token = strtok(NULL, ",");
        strcpy(fileUsername, token);

        decrypt(fileUsername);

        if (strcmp(fileUsername, username) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}