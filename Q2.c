#include <stdio.h>
#include <string.h>

struct Transaction {
    char type[10];
    float amount;
    char date[12];
};

struct Account {
    int accNumber;
    char name[30];
    char type[20];
    float balance;
    float interestRate;
    char creationDate[12];
    char lastTransactionDate[12];
    struct Transaction transactions[100];
    int transactionCount;
};

int main() {
    int n, i, j, choice;
    printf("Enter number of accounts: ");
    scanf("%d", &n);
    getchar();

    struct Account accounts[n];

    for(i = 0; i < n; i++) {
        accounts[i].transactionCount = 0;

        printf("\nEnter account number: ");
        scanf("%d", &accounts[i].accNumber);
        getchar();

        printf("Enter account holder name: ");
        fgets(accounts[i].name, 30, stdin);
        accounts[i].name[strcspn(accounts[i].name, "\n")] = 0;

        printf("Enter account type (Savings/Current/Fixed Deposit): ");
        fgets(accounts[i].type, 20, stdin);
        accounts[i].type[strcspn(accounts[i].type, "\n")] = 0;

        if(strcmp(accounts[i].type, "Savings") == 0) {
            accounts[i].balance = 1000;
            accounts[i].interestRate = 4;
        } else if(strcmp(accounts[i].type, "Current") == 0) {
            accounts[i].balance = 5000;
            accounts[i].interestRate = 0;
        } else {
            accounts[i].balance = 10000;
            accounts[i].interestRate = 7;
        }

        printf("Enter account creation date (dd/mm/yyyy): ");
        fgets(accounts[i].creationDate, 12, stdin);
        accounts[i].creationDate[strcspn(accounts[i].creationDate, "\n")] = 0;
        strcpy(accounts[i].lastTransactionDate, accounts[i].creationDate);
    }

    // Simple transaction example
    for(i = 0; i < n; i++) {
        printf("\nEnter number of transactions for account %d: ", accounts[i].accNumber);
        int t;
        scanf("%d", &t);
        getchar();

        for(j = 0; j < t; j++) {
            printf("Transaction type (Deposit/Withdrawal): ");
            fgets(accounts[i].transactions[j].type, 10, stdin);
            accounts[i].transactions[j].type[strcspn(accounts[i].transactions[j].type, "\n")] = 0;

            printf("Amount: ");
            scanf("%f", &accounts[i].transactions[j].amount);
            getchar();

            printf("Transaction date (dd/mm/yyyy): ");
            fgets(accounts[i].transactions[j].date, 12, stdin);
            accounts[i].transactions[j].date[strcspn(accounts[i].transactions[j].date, "\n")] = 0;

            if(strcmp(accounts[i].transactions[j].type, "Deposit") == 0) {
                accounts[i].balance += accounts[i].transactions[j].amount;
            } else {
                if(accounts[i].balance - accounts[i].transactions[j].amount >= 0)
                    accounts[i].balance -= accounts[i].transactions[j].amount;
                else
                    printf("Insufficient balance!\n");
            }
            strcpy(accounts[i].lastTransactionDate, accounts[i].transactions[j].date);
            accounts[i].transactionCount++;
        }
    }

    printf("\nAccount Summary:\n");
    for(i = 0; i < n; i++) {
        printf("Acc No: %d, Name: %s, Type: %s, Balance: %.2f, Interest Rate: %.2f%%, Last Transaction: %s\n",
               accounts[i].accNumber, accounts[i].name, accounts[i].type, accounts[i].balance, accounts[i].interestRate,
               accounts[i].lastTransactionDate);
    }

    return 0;
}

