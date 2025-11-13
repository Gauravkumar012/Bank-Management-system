#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store account details
struct Account {
    int accountNo;
    char name[50];
    float balance;
};

// Function prototypes
void createAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();
void displayAllAccounts();

int main() {
    int choice;
    while (1) {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");
        printf("1. Create New Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Display All Accounts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAllAccounts(); break;
            case 6:
                printf("Exiting program. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void createAccount() {
    struct Account acc;
    FILE *fp = fopen("bank.txt", "ab");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &acc.accountNo);
    printf("Enter name: ");
    getchar(); // to clear newline
    fgets(acc.name, 50, stdin);
    acc.name[strcspn(acc.name, "\n")] = '\0'; // remove newline
    printf("Enter initial deposit amount: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

void depositMoney() {
    FILE *fp = fopen("bank.txt", "rb+");
    struct Account acc;
    int accountNo;
    float amount;
    int found = 0;

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &accountNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accountNo == accountNo) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);
            acc.balance += amount;
            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);
            printf("Deposit successful! New balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

void withdrawMoney() {
    FILE *fp = fopen("bank.txt", "rb+");
    struct Account acc;
    int accountNo;
    float amount;
    int found = 0;

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &accountNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accountNo == accountNo) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amount);
            if (amount > acc.balance) {
                printf("Insufficient balance!\n");
            } else {
                acc.balance -= amount;
                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);
                printf("Withdrawal successful! New balance: %.2f\n", acc.balance);
            }
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

void checkBalance() {
    FILE *fp = fopen("bank.txt", "rb");
    struct Account acc;
    int accountNo;
    int found = 0;

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &accountNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accountNo == accountNo) {
            printf("\n--- Account Details ---\n");
            printf("Account No: %d\n", acc.accountNo);
            printf("Name: %s\n", acc.name);
            printf("Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

void displayAllAccounts() {
    FILE *fp = fopen("bank.txt", "rb");
    struct Account acc;

    if (fp == NULL) {
        printf("No accounts to display!\n");
        return;
    }

    printf("\n--- All Account Details ---\n");
    while (fread(&acc, sizeof(acc), 1, fp)) {
        printf("Account No: %d\n", acc.accountNo);
        printf("Name: %s\n", acc.name);
        printf("Balance: %.2f\n", acc.balance);
        printf("---------------------------\n");
    }

    fclose(fp);
}
