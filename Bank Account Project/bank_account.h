#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H
typedef struct account {
    char account_no[10];
    char owner_first_name[20];
    char owner_last_name[20];
    double balance;
}ACCOUNT;


#endif