#ifndef FILE_H
#define FILE_H

#define ADMIN_FILE "admins.csv"
#define TECHNICIAN_FILE "technicians.csv"
#define CUSTOMER_FILE "customers.csv"

typedef struct
{
    char id[20];
    char name[50];
    char phone[20];
    char dob[20];
    char username[30];
    char password[30];

} User;

typedef struct
{
    char serviceID[20];
    char customerID[20];
    char customerName[50];
    char vehicle[50];
    char problem[200];
    char status[30];
    char technicianID[20];

} Service;

#endif