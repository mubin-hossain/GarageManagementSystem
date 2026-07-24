#ifndef SESSION_H
#define SESSION_H

typedef struct
{
    char id[20];
    char name[50];
    char role[20];
    char username[30];

} Session;

extern Session currentUser;

#endif