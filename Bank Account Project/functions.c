#include <stdio.h>
#include "bank_account.h"
#include <string.h>
int read_accounts(ACCOUNT accounts[]) {
    int acc_count=0;
    FILE *in= fopen("accounts.txt", "r");
    if (in == NULL) {
        printf("Error! File is not found!\n");
        return -1;
    }
    while ( fscanf(in, "%s %s %s %lf", accounts[acc_count].account_no,
                                       accounts[acc_count].owner_first_name,
                                       accounts[acc_count].owner_last_name,
                                       &accounts[acc_count].balance) == 4) {
        acc_count++;
        if (acc_count >= MAX_ACCOUNT_SIZE) {
            break;
        }
    }
    fclose(in);
    return acc_count;
}

void print_menu(void) {
    printf("Please select the action you want to make:\n");
    printf("1) List all accounts\n");
    printf("2) Deposit\n");
    printf("3) Withdraw\n");
    printf("4) Transfer\n");
    printf("5) Delete an account\n");
    printf("6) Add an account\n");
    printf("7) Exit\n");
}

void print_accounts(ACCOUNT accounts[], int acc_count) {
    int i;
    for (i=0;i<acc_count;i++) {
        printf("AccountNo: %s\n", accounts[i].account_no);
        printf("Owner Name: %s\n", accounts[i].owner_first_name);
        printf("Owner Last Name: %s\n", accounts[i].owner_last_name);
        printf("Balance: %.2lf\n\n", accounts[i].balance);
    }
}

void print_one_account(ACCOUNT account) {
    printf("AccountNo: %s\n", account.account_no);
    printf("Owner Name: %s\n", account.owner_first_name);
    printf("Owner Last Name: %s\n", account.owner_last_name);
    printf("Balance: %.2lf\n\n", account.balance);
}

int deposit(ACCOUNT accounts[], int acc_count, char target_account_no[], double amount) {
    int i;
    for (i=0;i<acc_count;i++) {
        if (strcmp(target_account_no, accounts[i].account_no) == 0) {
            accounts[i].balance += amount;
            printf("Your deposit request has been fulfilled.\n");
            return 1;
        }
    }
    printf("Account not found.\n");
    return 0;
}

int withdraw(ACCOUNT accounts[], int acc_count, char target_account_no[], double amount) {
    int i;
    for (i=0;i<acc_count;i++) {
        if (strcmp(target_account_no, accounts[i].account_no)==0) {
            if (accounts[i].balance < amount) {
                printf("Insufficient balance.\n");
                return 0;
            }
            else if (amount<0) {
                printf("Invalid amount.\n");
                return 0;
            }
            else {
                accounts[i].balance -= amount;
                printf("Your withdraw request has been fulfilled.\n");
                return 1;
            }
        }
    }
    return 0;
}

int write_accounts(ACCOUNT accounts[], int acc_count) {
    FILE *out = fopen("accounts.txt", "w");
    int i;
    if (out ==NULL) {
        printf("Error! Cannot be opened for writing!\n");
        return 1;
    }
    for (i=0;i<acc_count;i++) {
        fprintf(out, "%s %s %s %.2lf\n", accounts[i].account_no,
                                         accounts[i].owner_first_name,
                                         accounts[i].owner_last_name,
                                         accounts[i].balance);
    }
    fclose(out);
    return 0;
}

void account_sorting(ACCOUNT accounts[], int acc_count) {
    int i, j;
    ACCOUNT temp;

    for (i=0;i<acc_count-1;i++) {
        for (j=0;j<acc_count-1-i;j++) {
            if (accounts[j].balance > accounts[j+1].balance) {
                temp=accounts[j];
                accounts[j]=accounts[j+1];
                accounts[j+1]=temp;
            }
        }
    }
}

int find_account_index(ACCOUNT accounts[], int acc_count, char target_account_no[]) {
    int i, index=0;
    for (i=0;i<acc_count;i++) {
        if (strcmp(target_account_no, accounts[i].account_no)==0) {
            index=i;
            return index;
        }
    }
    return -1;
}
int validate_amount(double amount) {
    if (amount <0) {
        printf("Invalid amount.\n");
        return 0;
    }
    else {
        return 1;
    }
}
int validate_account_no(char account_no[]) {
    int length=0;
    char *s;
    for (s=account_no; *s;s++) {
        length++;
    }
    if (length> MAX_ACCOUNT_NO_LENGTH) {
        printf("Invalid account number. It should be at most %d characters long.\n", MAX_ACCOUNT_NO_LENGTH);
        return 0;
    }
    else {
        return 1;
    }
}

void search_by_account_no(ACCOUNT accounts[], int acc_count, char account_no[]) {
    int index=find_account_index(accounts, acc_count, account_no);
    if (index != -1) {
        print_one_account(accounts[index]);
    }
}
void search_by_name(ACCOUNT accounts[], int acc_count, char first_name[], char last_name[]) {
    int i;
    for (i=0;i<acc_count;i++) {
        if ((strcmp(first_name, accounts[i].owner_first_name)==0)&&(strcmp(last_name, accounts[i].owner_last_name)==0)) {
            print_one_account(accounts[i]);
        }
    }
}
double total_balance(ACCOUNT accounts[], int acc_count) {
    double total=0;
    int i;
    for (i=0;i<acc_count;i++) {
        total += accounts[i].balance;
    }
    return total;
}
void find_richest(ACCOUNT accounts[], int acc_count) {
    int i, index=0;
    double max=0;
    max=accounts[0].balance;
    for (i=0;i<acc_count;i++) {
        if ( accounts[i].balance > max) {
            max=accounts[i].balance;
            index=i;
        }
    }
    printf("Richest account: %s\n", accounts[index].account_no);
}
void find_poorest(ACCOUNT accounts[], int acc_count){
    int i, index=0;
    double min=0;
    min=accounts[0].balance;
    for (i=0;i<acc_count;i++) {
        if ( accounts[i].balance < min) {
            min=accounts[i].balance;
            index=i;
        }
    }
    printf("Poorest account: %s\n", accounts[index].account_no);
}

int transfer(ACCOUNT accounts[], int acc_count, char source_acc[], char target_acc[], double amount) {
    int i;
    if (withdraw(accounts, acc_count, source_acc, amount)){
        if (deposit(accounts, acc_count, target_acc, amount)) {
            printf("Transfer has been completed\n");
            return 1;
        }
        else {
            deposit(accounts, acc_count, source_acc, amount);
            printf("Transfer has not been completed\n");
            return 0;
        }
    }
    return 0;
}
int add_account(ACCOUNT **accounts, int acc_count) {
    char new_account_no[MAX_ACCOUNT_NO_LENGTH];
    char first_name[20];
    char last_name[20];
    double balance;
    ACCOUNT *new_account_array;
    if (acc_count >= MAX_ACCOUNT_SIZE) {
        return acc_count;
    }
    printf("Please enter the new account number:\n");
    scanf("%s", new_account_no);
    printf("Please enter the first name: (Names should have length less then 20!)\n");
    scanf("%s", first_name);
    printf("Please enter the last name: (Names should have length less then 20!)\n");
    scanf("%s", last_name);
    printf("Please enter the initial balance:\n");
    scanf("%lf", &balance);
    if (find_account_index(*accounts, acc_count, new_account_no)!=-1) {
        printf("Account number already exists. Please enter a unique account number.\n");
        return acc_count;
    }
    if (validate_account_no(new_account_no) == 0) {
        return acc_count;
    }
    if (validate_amount(balance) == 0) {
        return acc_count;
    }
    new_account_array = realloc(*accounts, (acc_count + 1) * sizeof(ACCOUNT));
    if (new_account_array == NULL) {
        printf("Memory allocation failed!\n");
        return acc_count;
    }
    *accounts=new_account_array;

    strcpy((*accounts)[acc_count].account_no,new_account_no);
    strcpy((*accounts)[acc_count].owner_first_name, first_name);
    strcpy((*accounts)[acc_count].owner_last_name, last_name);
    (*accounts)[acc_count].balance = balance;
    acc_count++;
    return acc_count;
}
int delete_account(ACCOUNT **accounts, int acc_count) {
    char target_account_no[MAX_ACCOUNT_NO_LENGTH];
    int index, i;
    ACCOUNT *new_account_array;

    printf("Please enter the account number you want to delete:\n");
    scanf("%s", target_account_no);
    index=find_account_index(*accounts, acc_count, target_account_no);
    if (index==-1) {
        printf("Account not found.\n");
        return acc_count;
    }
    for (i=index;i+1<acc_count;i++) {
        (*accounts)[i]=(*accounts)[i+1];
    }
    acc_count--;
    if (acc_count==0) {
        free(*accounts);
        *accounts=NULL;
    }
    else {
        new_account_array=realloc(*accounts, (acc_count)*sizeof(ACCOUNT));
        if (new_account_array==NULL) {
            printf("Memory allocation failed!\n");
            return acc_count;
        }
        *accounts=new_account_array;
    }
    printf("Account deleted successfully.\n");
    return acc_count;
}



