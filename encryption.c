#include <stdio.h>
#include <string.h>

#include "encryption.h"
#include "file.h"

void encrypt(char text[])
{
    int i;

    for (i = 0; text[i] != '\0'; i++)
    {
        text[i] = text[i] + 1;
    }
}

void decrypt(char text[])
{
    int i;

    for (i = 0; text[i] != '\0'; i++)
    {
        text[i] = text[i] - 1;
    }
}