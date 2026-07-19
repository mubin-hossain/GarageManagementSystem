#ifndef AUTH_H
#define AUTH_H

void login(char role[]);

int verifyUser(char role[], char username[], char password[]);

void forgotPassword(char role[]);

void resetPassword(char role[], char username[], char dob[]);

int updatePassword(char role[], char username[], char dob[], char newPassword[]);

#endif