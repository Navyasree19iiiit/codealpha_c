

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

// Function to create account
void createAccount() {
    FILE *fp;
    struct Account a;

    fp = fopen("bank.dat", "ab");

    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(a), 1, fp);

    fclose(fp);

    printf("Account created successfully!\n");
}

// Function to display all accounts
void displayAccounts() {
    FILE *fp;
    struct Account a;

    fp = fopen("bank.dat", "rb");

    if(fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("\n======= Account Details =======\n");

    while(fread(&a, sizeof(a), 1, fp)) {
        printf("Account No : %d\n", a.accNo);
        printf("Name       : %s\n", a.name);
        printf("Balance    : %.2f\n", a.balance);
        printf("-------------------------------\n");
    }

    fclose(fp);
}

// Function to search account
void searchAccount() {
    FILE *fp;
    struct Account a;
    int accNo, found = 0;

    fp = fopen("bank.dat", "rb");

    if(fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("\nEnter Account Number to Search: ");
    scanf("%d", &accNo);

    while(fread(&a, sizeof(a), 1, fp)) {
        if(a.accNo == accNo) {
            printf("\nAccount Found!\n");
            printf("Account No : %d\n", a.accNo);
            printf("Name       : %s\n", a.name);
            printf("Balance    : %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Account not found!\n");
    }

    fclose(fp);
}

// Function to deposit money
void depositMoney() {
    FILE *fp;
    struct Account a;
    int accNo, found = 0;
    float amount;

    fp = fopen("bank.dat", "rb+");

    if(fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    while(fread(&a, sizeof(a), 1, fp)) {
        if(a.accNo == accNo) {
            a.balance += amount;

            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            printf("Amount deposited successfully!\n");
            printf("Updated Balance: %.2f\n", a.balance);

            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Account not found!\n");
    }

    fclose(fp);
}

// Function to withdraw money
void withdrawMoney() {
    FILE *fp;
    struct Account a;
    int accNo, found = 0;
    float amount;

    fp = fopen("bank.dat", "rb+");

    if(fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);

    while(fread(&a, sizeof(a), 1, fp)) {
        if(a.accNo == accNo) {

            if(amount > a.balance) {
                printf("Insufficient balance!\n");
            } else {
                a.balance -= amount;

                fseek(fp, -sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);

                printf("Amount withdrawn successfully!\n");
                printf("Remaining Balance: %.2f\n", a.balance);
            }

            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Account not found!\n");
    }

    fclose(fp);
}

// Function to delete account
void deleteAccount() {
    FILE *fp, *temp;
    struct Account a;
    int accNo, found = 0;

    fp = fopen("bank.dat", "rb");

    if(fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    printf("\nEnter Account Number to Delete: ");
    scanf("%d", &accNo);

    while(fread(&a, sizeof(a), 1, fp)) {
        if(a.accNo == accNo) {
            found = 1;
        } else {
            fwrite(&a, sizeof(a), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("bank.dat");
    rename("temp.dat", "bank.dat");

    if(found) {
        printf("Account deleted successfully!\n");
    } else {
        printf("Account not found!\n");
    }
}

// Main function
int main() {
    int choice;

    while(1) {
        printf("\n========= BANK MANAGEMENT SYSTEM =========\n");
        printf("1. Create Account\n");
        printf("2. Display All Accounts\n");
        printf("3. Search Account\n");
        printf("4. Deposit Money\n");
        printf("5. Withdraw Money\n");
        printf("6. Delete Account\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                createAccount();
                break;

            case 2:
                displayAccounts();
                break;

            case 3:
                searchAccount();
                break;

            case 4:
                depositMoney();
                break;

            case 5:
                withdrawMoney();
                break;

            case 6:
                deleteAccount();
                break;

            case 7:
                printf("Thank you for using Bank Management System!\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}