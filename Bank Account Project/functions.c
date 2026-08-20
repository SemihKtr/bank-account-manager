#include <stdio.h>
#include "bank_account.h"
#include <string.h>
int read_accounts(ACCOUNT **accounts) {
    int acc_count=0;
    FILE *in= fopen("accounts.txt", "r");
    if (in == NULL) {
        printf("Error! File is not found!\n");
        return -1;
    }
    *accounts=malloc(sizeof(ACCOUNT)*MAX_ACCOUNT_SIZE);
    while ( fscanf(in, "%s %s %s %lf", (*accounts)[acc_count].account_no,
                                       (*accounts)[acc_count].owner_first_name,
                                       (*accounts)[acc_count].owner_last_name,
                                       (&(*accounts)[acc_count].balance)) == 4) {
        acc_count++;
        if (acc_count >= MAX_ACCOUNT_SIZE) {
            printf("Error! Too many accounts!\n");
            return -1;
        }
    }
    if (acc_count ==0) {
        printf("Error! No accounts found!\n");
        return -1;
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
    printf("7) Find the richest account.\n");
    printf("8) Find the poorest account.\n");
    printf("9) Find the informations of an account by account number.\n");
    printf("10) Find the informations of an account by owner name.\n");
    printf("11) See the total balance.\n");
    printf("12) Exit\n\n");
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

int validate_amount(double amount) {
    if (amount <=0) {
        printf("Invalid amount.\n\n");
        return 0;
    }
    else {
        return 1;
    }
}

int write_accounts(ACCOUNT **accounts, int acc_count) {
    FILE *out = fopen("accounts.txt", "w");
    int i;
    if (out ==NULL) {
        printf("Error! Cannot be opened for writing!\n\n");
        return 1;
    }
    for (i=0;i<acc_count;i++) {
        fprintf(out, "%s %s %s %.2lf\n", (*accounts)[i].account_no,
                                         (*accounts)[i].owner_first_name,
                                         (*accounts)[i].owner_last_name,
                                         (*accounts)[i].balance);
    }
    fclose(out);
    return 0;
}

int validate_account_no(char account_no[]) {
    int length=0;
    char *s;
    for (s=account_no; *s;s++) {
        length++;
    }
    if (length >= MAX_ACCOUNT_NO_LENGTH) {
        printf("Invalid account number. It should be at most %d characters long.\n", MAX_ACCOUNT_NO_LENGTH);
        return 0;
    }
    else {
        return 1;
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

int deposit(ACCOUNT accounts[], int acc_count) {
    char target_account_no[MAX_ACCOUNT_NO_LENGTH];
    double amount;
    int result;
    printf("Please enter the account number you want to deposit:\n");
    if (scanf("%10s", target_account_no)!=1) {
        printf("Invalid input. Please enter a valid account number.\n\n");
        while (getchar() != '\n');
        return 0;
    }

    printf("Please enter the amount you want to deposit:\n");
    if (scanf("%lf", &amount)!=1) {
        printf("Invalid input. Please enter a valid amount.\n\n");
        while (getchar() != '\n');
        return 0;
    }

    result=deposit_core(accounts, acc_count, target_account_no, amount);
    if (result) {
        printf("Deposit has been completed\n\n");
        write_accounts(&accounts, acc_count);
        return 1;
    }
    else {
        printf("Deposit has not been completed\n\n");
        return 0;
    }
}

int withdraw(ACCOUNT accounts[], int acc_count) {
    char target_account_no[MAX_ACCOUNT_NO_LENGTH];
    double amount;
    int result;
    printf("Please enter the account number you want to withdraw:\n");
    if (scanf("%10s", target_account_no)!=1) {
        printf("Invalid input. Please enter a valid account number.\n\n");
        while (getchar() != '\n');
        return 0;
    }
    printf("Please enter the amount you want to withdraw:\n");
    if (scanf("%lf", &amount)!=1) {
        printf("Invalid input. Please enter a valid amount.\n\n");
        while (getchar() != '\n');
        return 0;
    }
    result=withdraw_core(accounts, acc_count, target_account_no, amount);
    if (result) {
        printf("Withdrawal has been completed\n\n");
        write_accounts(&accounts, acc_count);
        return 1;
    }
    else {
        printf("Withdrawal has not been completed\n\n");
        return 0;
    }
}

int deposit_core(ACCOUNT accounts[], int acc_count, char target_account_no[], double amount) {
    int index;
    if (validate_amount(amount) && validate_account_no(target_account_no)) {
        index=find_account_index(accounts, acc_count, target_account_no);
        if (index >= 0) {
            accounts[index].balance += amount;
            return 1;
        }
        printf("Account not found.\n\n");
        return 0;
    }
    return 0;
}

int withdraw_core(ACCOUNT accounts[], int acc_count, char target_account_no[], double amount) {
    int index;
    if (validate_amount(amount) && validate_account_no(target_account_no)) {
        index=find_account_index(accounts, acc_count, target_account_no);
        if (index >= 0) {
            if (accounts[index].balance < amount) {
                printf("Insufficient balance.\n\n");
                return 0;
            }
            else {
                accounts[index].balance -= amount;
                return 1;
            }
        }
    }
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

void search_by_account_no(ACCOUNT accounts[], int acc_count) {
    char account_no[MAX_ACCOUNT_NO_LENGTH];
    int index;
    printf("Please enter the account number you want to search:\n");
    if (scanf("%10s", account_no)!=1) {
        printf("Invalid input. Please enter a valid account number.\n\n");
        while (getchar() != '\n');
        return;
    }
    index=find_account_index(accounts, acc_count, account_no);
    if (index != -1) {
        print_one_account(accounts[index]);
    }
    else {
        printf("Account not found.\n\n");
    }
}

void search_by_name(ACCOUNT accounts[], int acc_count) {
    char first_name[MAX_ACCOUNT_NO_LENGTH];
    char last_name[MAX_ACCOUNT_NO_LENGTH];
    int i;
    printf("Please enter the first name:\n");
    if (scanf("%20s", first_name)!=1) {
        printf("Invalid input. Please enter a valid first name.\n\n");
        while (getchar() != '\n');
        return;
    }
    printf("Please enter the last name:\n");
    if (scanf("%20s", last_name)!=1) {
        printf("Invalid input. Please enter a valid last name.\n\n");
        while (getchar() != '\n');
        return;
    }
    for (i=0;i<acc_count;i++) {
        if ((strcmp(first_name, accounts[i].owner_first_name)==0)&&(strcmp(last_name, accounts[i].owner_last_name)==0)) {
            print_one_account(accounts[i]);
            return;
        }
    }
    printf("Account not found.\n\n");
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
    if (acc_count==0) {
        printf("No accounts available.\n\n");
        return;
    }
    max=accounts[0].balance;
    for (i=0;i<acc_count;i++) {
        if ( accounts[i].balance > max) {
            max=accounts[i].balance;
            index=i;
        }
    }
    print_one_account(accounts[index]);
}

void find_poorest(ACCOUNT accounts[], int acc_count){
    int i, index=0;
    double min=0;
    if (acc_count==0) {
        printf("No accounts available.\n\n");
        return;
    }
    min=accounts[0].balance;
    for (i=0;i<acc_count;i++) {
        if ( accounts[i].balance < min) {
            min=accounts[i].balance;
            index=i;
        }
    }
    print_one_account(accounts[index]);
}

int transfer(ACCOUNT accounts[], int acc_count) {
    char source_acc[MAX_ACCOUNT_NO_LENGTH];
    char target_acc[MAX_ACCOUNT_NO_LENGTH];
    double amount;
    printf("Please enter the source account number:\n");
    if (scanf("%10s", source_acc)!=1) {
        printf("Invalid input. Please enter a valid account number.\n\n");
        while (getchar() != '\n')
            ;
        return 0;
    }
    printf("Please enter the target account number:\n");
    if (scanf("%10s", target_acc)!=1) {
        printf("Invalid input. Please enter a valid account number.\n\n");
        while (getchar() != '\n')
            ;
        return 0;
    }
    printf("Please enter the amount you want to transfer:\n");
    if (scanf("%lf", &amount)!=1) {
        printf("Invalid input. Please enter a valid amount.\n\n");
        while (getchar() != '\n')
            ;
        return 0;
    }
    if (source_acc[0]=='\0' || target_acc[0]=='\0') {
        printf("Account numbers cannot be empty.\n\n");
        return 0;
    }
    if (strcmp(source_acc, target_acc) == 0) {
        printf("Source and target account numbers cannot be the same.\n\n");
        return 0;
    }
    if (validate_amount(amount)==0) {
        return 0;
    }

    if (withdraw_core(accounts, acc_count, source_acc, amount)) {
        if (deposit_core(accounts, acc_count, target_acc, amount)) {
            printf("Transfer has been completed\n\n");
            write_accounts(&accounts, acc_count);
            return 1;
        }
        else {
            deposit_core(accounts, acc_count, source_acc, amount);
            printf("Transfer has not been completed\n\n");
            return 0;
        }
    }
    return 0;
}

int add_account(ACCOUNT **accounts, int acc_count) {
    char new_account_no[MAX_ACCOUNT_NO_LENGTH];
    char first_name[MAX_NAMES_LENGTH];
    char last_name[MAX_NAMES_LENGTH];
    double balance;
    ACCOUNT *new_account_array;
    if (acc_count >= MAX_ACCOUNT_SIZE) {
        return acc_count;
    }
    printf("Please enter the new account number:\n");
    if (scanf("%10s", new_account_no)!=1) {
        printf("Invalid input. Please enter a valid account number.\n\n");
        while (getchar() != '\n');
        return acc_count;
    }
    printf("Please enter the first name: (Names should have length less then 20!)\n");
    if (scanf("%20s", first_name)!=1) {
        printf("Invalid input. Please enter a valid first name.\n\n");
        while (getchar() != '\n');
        return acc_count;
    }
    printf("Please enter the last name: (Names should have length less then 20!)\n");
    if (scanf("%20s", last_name)!=1) {
        printf("Invalid input. Please enter a valid last name.\n\n");
        while (getchar() != '\n');
        return acc_count;
    }
    printf("Please enter the initial balance:\n");
    if (scanf("%lf", &balance)!=1) {
        printf("Invalid input. Please enter a valid amount.\n\n");
        while (getchar() != '\n');
        return acc_count;
    }
    if (find_account_index(*accounts, acc_count, new_account_no)!=-1) {
        printf("Account number already exists. Please enter a unique account number.\n\n");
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
        printf("Memory allocation failed!\n\n");
        return acc_count;
    }
    *accounts=new_account_array;

    strcpy((*accounts)[acc_count].account_no,new_account_no);
    strcpy((*accounts)[acc_count].owner_first_name, first_name);
    strcpy((*accounts)[acc_count].owner_last_name, last_name);
    (*accounts)[acc_count].balance = balance;
    acc_count++;
    write_accounts(accounts, acc_count);
    return acc_count;
}

int delete_account(ACCOUNT **accounts, int acc_count) {
    char target_account_no[MAX_ACCOUNT_NO_LENGTH];
    int index, i;
    ACCOUNT *new_account_array;

    printf("Please enter the account number you want to delete:\n");
    if (scanf("%9s", target_account_no)!=1) {
        printf("Invalid input. Please enter a valid account number.\n\n");
        while (getchar() != '\n');
        return acc_count;
    }
    index=find_account_index(*accounts, acc_count, target_account_no);
    if (index==-1) {
        printf("Account not found.\n\n");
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
            printf("Memory allocation failed!\n\n");
            return acc_count;
        }
        *accounts=new_account_array;
    }
    printf("Account deleted successfully.\n\n");
    write_accounts(accounts, acc_count);
    return acc_count;
}
