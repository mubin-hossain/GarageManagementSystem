#ifndef CUSTOMER_H
#define CUSTOMER_H

typedef struct
{
    char role[20];
    char id[20];
    char name[50];
    char phone[20];
    char dob[20];
    char username[30];
    char password[30];

} User;

void customerRegistration();
void generateCustomerID(char id[]);

#endif