#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "accounts.dat"

// Structure to represent a bank account
struct Account {
    int accNo;
    char holderName[50];
    char accType[20];
    double balance;
};

// Function prototypes
void createAccount();
void depositMoney();
void withdrawMoney();
void balanceEnquiry();
int accountExists(int accNo);
void clearInputBuffer();

int main() {
    int choice;

    while (1) {
        printf("\n========================================\n");
        printf("      BANK ACCOUNT MANAGEMENT SYSTEM    \n");
        printf("========================================\n");
        printf("1. Create New Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice (1-5): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                depositMoney();
                break;
            case 3:
                withdrawMoney();
                break;
            case 4:
                balanceEnquiry();
                break;
            case 5:
                printf("Thank you for using our banking system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select a valid option (1-5).\n");
        }
    }

    return 0;
}

// Helper function to clear leftover characters in stdin
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Helper function to check if an Account Number already exists
int accountExists(int accNo) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        return 0;
    }

    struct Account acc;
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNo == accNo) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// 1. Create a new bank account
void createAccount() {
    struct Account acc;
    FILE *fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Error: Unable to open database file.\n");
        return;
    }

    printf("\n--- Create New Bank Account ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &acc.accNo) != 1 || acc.accNo <= 0) {
        printf("Error: Invalid account number.\n");
        clearInputBuffer();
        fclose(fp);
        return;
    }
    clearInputBuffer();

    if (accountExists(acc.accNo)) {
        printf("Error: Account Number %d already exists!\n", acc.accNo);
        fclose(fp);
        return;
    }

    printf("Enter Account Holder Name: ");
    fgets(acc.holderName, sizeof(acc.holderName), stdin);
    acc.holderName[strcspn(acc.holderName, "\n")] = '\0';

    printf("Enter Account Type (Savings/Current): ");
    fgets(acc.accType, sizeof(acc.accType), stdin);
    acc.accType[strcspn(acc.accType, "\n")] = '\0';

    printf("Enter Initial Deposit Amount: ");
    if (scanf("%lf", &acc.balance) != 1 || acc.balance < 0) {
        printf("Error: Initial balance cannot be negative.\n");
        clearInputBuffer();
        fclose(fp);
        return;
    }
    clearInputBuffer();

    fwrite(&acc, sizeof(struct Account), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

// 2. Deposit money into an existing account
void depositMoney() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("\nNo accounts found. Please create an account first.\n");
        return;
    }

    int targetAcc, found = 0;
    double amount;
    struct Account acc;

    printf("\n--- Deposit Money ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &targetAcc);
    clearInputBuffer();

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNo == targetAcc) {
            found = 1;
            printf("Account Holder: %s | Current Balance: %.2lf\n", acc.holderName, acc.balance);
            printf("Enter Amount to Deposit: ");

            if (scanf("%lf", &amount) != 1 || amount <= 0) {
                printf("Error: Deposit amount must be greater than zero.\n");
                clearInputBuffer();
                break;
            }
            clearInputBuffer();

            acc.balance += amount;

            // Move file pointer back one record to overwrite updated balance
            fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
            fwrite(&acc, sizeof(struct Account), 1, fp);

            printf("Deposit successful! Updated Balance: %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found) {
        printf("Account Number %d not found.\n", targetAcc);
    }

    fclose(fp);
}

// 3. Withdraw money from an existing account
void withdrawMoney() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("\nNo accounts found. Please create an account first.\n");
        return;
    }

    int targetAcc, found = 0;
    double amount;
    struct Account acc;

    printf("\n--- Withdraw Money ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &targetAcc);
    clearInputBuffer();

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNo == targetAcc) {
            found = 1;
            printf("Account Holder: %s | Current Balance: %.2lf\n", acc.holderName, acc.balance);
            printf("Enter Amount to Withdraw: ");

            if (scanf("%lf", &amount) != 1 || amount <= 0) {
                printf("Error: Withdrawal amount must be greater than zero.\n");
                clearInputBuffer();
                break;
            }
            clearInputBuffer();

            if (amount > acc.balance) {
                printf("Error: Insufficient balance! Transaction declined.\n");
                break;
            }

            acc.balance -= amount;

            // Move file pointer back one record to overwrite updated balance
            fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
            fwrite(&acc, sizeof(struct Account), 1, fp);

            printf("Withdrawal successful! Remaining Balance: %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found) {
        printf("Account Number %d not found.\n", targetAcc);
    }

    fclose(fp);
}

// 4. Check account details and current balance
void balanceEnquiry() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo accounts found. Please create an account first.\n");
        return;
    }

    int targetAcc, found = 0;
    struct Account acc;

    printf("\n--- Balance Enquiry ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &targetAcc);
    clearInputBuffer();

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNo == targetAcc) {
            printf("\n========================================\n");
            printf("           ACCOUNT SUMMARY              \n");
            printf("========================================\n");
            printf("Account Number : %d\n", acc.accNo);
            printf("Holder Name    : %s\n", acc.holderName);
            printf("Account Type   : %s\n", acc.accType);
            printf("Current Balance: %.2lf\n", acc.balance);
            printf("========================================\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account Number %d not found.\n", targetAcc);
    }

    fclose(fp);
}
