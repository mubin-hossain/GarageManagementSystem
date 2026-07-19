#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "validation.h"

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