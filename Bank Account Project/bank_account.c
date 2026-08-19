#include "bank_account.h"

int main() {
    ACCOUNT *accounts=NULL;
    int acc_count=read_accounts(*accounts);
    int choice;
    if (acc_count>0) {
        print_menu();
        scanf("%d", &choice);
    }
    else {
        return 0;
    }
}