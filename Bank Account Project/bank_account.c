#include "bank_account.h"

int main(void) {
    ACCOUNT *accounts=NULL;
    int acc_count=read_accounts(&accounts);
    int choice=-1;
    int loop_cond=1;
    double total;
    if (acc_count<0) {
        return 0;
    }
    while (loop_cond) {
        print_menu();
        if (scanf("%d", &choice)==1){
        switch (choice) {
            case 1:
                print_accounts(accounts, acc_count);
                break;
            case 2:
                deposit(accounts, acc_count);
                break;
            case 3:
                withdraw(accounts, acc_count);
                break;
            case 4:
                transfer(accounts, acc_count);
                break;
            case 5:
                acc_count=delete_account(&accounts, acc_count);
                break;
            case 6:
                acc_count=add_account(&accounts, acc_count);
                break;
            case 7:
                find_richest(accounts, acc_count);
                break;
            case 8:
                find_poorest(accounts, acc_count);
                break;
            case 9:
                search_by_account_no(accounts, acc_count);
                break;
            case 10:
                search_by_name(accounts, acc_count);
                break;
            case 11:
                total=total_balance(accounts, acc_count);
                printf("Total balance: %.2f\n\n", total);
                break;
            case 12:
                loop_cond=0;
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
            }
        }
        else {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
        }
    }
    account_sorting(accounts, acc_count);
    write_accounts(&accounts, acc_count);
    free(accounts);
    return 0;
}