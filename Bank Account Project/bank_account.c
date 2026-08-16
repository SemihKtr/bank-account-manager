#include <stdio.h>
#include "bank_account.h"
#include <string.h>
#define MAX 100
int main() {
    FILE *in, *out;
    int index=0,i ,j, one_or_two;
    ACCOUNT accounts[MAX], temp;
    char target_account_no[10];
    double amount;

    in = fopen("accounts.txt", "r");
    if (in == NULL ) {
        printf("Error! File is not found!\n");
        return 1;
    }
    while (fscanf(in, "%s %s %s %lf", accounts[index].account_no,
                                      accounts[index].owner_first_name,
                                      accounts[index].owner_last_name,
                                      &accounts[index].balance) == 4) {
        index++;
    }

    fclose(in);
    while (1) {
        printf("Please Enter '1' for listing accounts, '2' for deposit, '3' for withdraw, and '4' for exit.\n");
        scanf("%d", &one_or_two);
        if (one_or_two == 1) {
            for (i=0;i<index;i++) {
                printf("AccountNo: %s\n",accounts[i].account_no);
                printf("Owner Name: %s\n", accounts[i].owner_first_name);
                printf("Owner Last Name: %s\n", accounts[i].owner_last_name);
                printf("Balance: %.2lf\n\n", accounts[i].balance);
            }
        }
        else if (one_or_two == 2) {
            printf("Please enter the no of account you want to make change.\n");
            scanf("%s", target_account_no);
            printf("Please enter the amount you want to deposit.\n");
            scanf("%lf", &amount);
            for (i=0;i<index;i++) {
                if (!(strcmp(target_account_no, accounts[i].account_no))) {
                    accounts[i].balance +=amount;
                    printf("Your deposit request has been fulfilled.\n");

                    break;
                }
            }
        }
        else if (one_or_two == 3) {
            printf("Please enter the no of account you want to make change.\n");
            scanf("%s", target_account_no);
            printf("Please enter the amount you want to withdraw.\n");
            scanf("%lf", &amount);
            for (i=0;i<index;i++) {
                if (!(strcmp(target_account_no, accounts[i].account_no))) {
                    if (accounts[i].balance >= amount) {
                        accounts[i].balance -= amount;
                        printf("Your withdraw request has been fulfilled.\n");
                        break;
                    }
                    else {
                        printf("Your withdraw request has been rejected.You don't have enough balance!\n");
                    }
                }
            }
        }

        else if (one_or_two == 4) {
            break;}
        else
        {
            printf("Unvalid entry.Try Again!\n");
        }
    }

    for (i=0;i<index-1;i++) {
        for (j=0;j<index-1-i;j++) {
            if (accounts[j].balance < accounts[j+1].balance) {
                temp = accounts[j];
                accounts[j] = accounts[j+1];
                accounts[j+1] = temp;
            }
        }
    }
    out = fopen("accounts.txt", "w");
    for (i=0;i<index;i++) {
        fprintf(out, "%s %s %s %.2f\n", accounts[i].account_no,
                                        accounts[i].owner_first_name,
                                        accounts[i].owner_last_name,
                                        accounts[i].balance);
    }
    fclose(out);

    return 0;

}
