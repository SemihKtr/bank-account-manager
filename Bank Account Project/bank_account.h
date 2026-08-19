#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H
#define MAX_ACCOUNT_SIZE 100
#define MAX_ACCOUNT_NO_LENGTH 10
#define MAX_NAMES_LENGTH 20
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct account {
    char account_no[10];
    char owner_first_name[20];
    char owner_last_name[20];
    double balance;
}ACCOUNT;

void print_menu(void);
int read_accounts(ACCOUNT **accounts);
void print_accounts(ACCOUNT accounts[], int acc_count);
int deposit(ACCOUNT accounts[], int acc_count);
int withdraw(ACCOUNT accounts[], int acc_count);
int write_accounts(ACCOUNT **accounts, int acc_count);
void account_sorting(ACCOUNT accounts[], int acc_count);
int find_account_index(ACCOUNT accounts[], int acc_count, char target_account_no[]);
int validate_account_no(char account_no[]);
void search_by_name(ACCOUNT accounts[], int acc_count, char first_name[], char last_name[]);
void search_by_account_no(ACCOUNT accounts[], int acc_count, char account_no[]);
double total_balance(ACCOUNT accounts[], int acc_count);
void find_richest(ACCOUNT accounts[], int acc_count);
void find_poorest(ACCOUNT accounts[], int acc_count);
int add_account(ACCOUNT **accounts, int acc_count);
int transfer(ACCOUNT accounts[], int acc_count);
int delete_account(ACCOUNT **accounts, int acc_count);
int deposit_core(ACCOUNT accounts[], int acc_count, char target_account_no[], double amount);
int withdraw_core(ACCOUNT accounts[], int acc_count, char target_account_no[], double amount);




#endif