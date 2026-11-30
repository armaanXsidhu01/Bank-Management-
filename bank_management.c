#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure representing a customer bank account
typedef struct {
    int accountNumber;
    char name[100];
    char accountType[20]; // "Savings" or "Current"
    double balance;
} Account;

// Function Prototypes
void createAccount(Account **accounts, int *count, int *capacity);
void depositMoney(Account *accounts, int count);
void withdrawMoney(Account *accounts, int count);
void checkBalance(const Account *accounts, int count);
void calculateInterest(const Account *accounts, int count);
void displayAllAccounts(const Account *accounts, int count);
int findAccountIndex(const Account *accounts, int count, int accNum);
void clearInputBuffer(void);

int main(void) {
    int capacity = 2; // Initial dynamic array capacity
    int count = 0;    // Current number of accounts
    int choice;

    // Allocate initial memory using malloc()
    Account *accounts = (Account *)malloc(capacity * sizeof(Account));
    if (accounts == NULL) {
        fprintf(stderr, "Fatal Error: Memory allocation failed.\n");
        return 1;
    }

    do {
        printf("\n=========================================\n");
        printf("        BANKING MANAGEMENT SYSTEM        \n");
        printf("=========================================\n");
        printf("1. Create New Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Account Balance\n");
        printf("5. Compute Simple Interest (Savings)\n");
        printf("6. Display All Accounts\n");
        printf("7. Exit\n");
        printf("-----------------------------------------\n");
        printf("Enter your choice (1-7): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a numeric choice.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                createAccount(&accounts, &count, &capacity);
                break;
            case 2:
                depositMoney(accounts, count);
                break;
            case 3:
                withdrawMoney(accounts, count);
                break;
            case 4:
                checkBalance(accounts, count);
                break;
            case 5:
                calculateInterest(accounts, count);
                break;
            case 6:
                displayAllAccounts(accounts, count);
                break;
            case 7:
                printf("Exiting system. Freeing allocated memory...\n");
                break;
            default:
                printf("Invalid option! Please choose between 1 and 7.\n");
        }
    } while (choice != 7);

    // Free dynamically allocated memory before exit
    free(accounts);
    accounts = NULL;

    return 0;
}

// Helper: Clear stdin buffer to prevent infinite loops on bad input
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Helper: Locate an account by account number; returns index or -1 if not found
int findAccountIndex(const Account *accounts, int count, int accNum) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountNumber == accNum) {
            return i;
        }
    }
    return -1;
}

// Create a new account and expand dynamic memory if capacity is reached
void createAccount(Account **accounts, int *count, int *capacity) {
    if (*count == *capacity) {
        int newCapacity = (*capacity) * 2;
        Account *temp = (Account *)realloc(*accounts, newCapacity * sizeof(Account));
        if (temp == NULL) {
            printf("Error: Unable to expand account storage.\n");
            return;
        }
        *accounts = temp;
        *capacity = newCapacity;
    }

    Account newAcc;
    printf("\n--- Create New Account ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &newAcc.accountNumber) != 1 || newAcc.accountNumber <= 0) {
        printf("Error: Account number must be a positive integer.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (findAccountIndex(*accounts, *count, newAcc.accountNumber) != -1) {
        printf("Error: Account number %d already exists.\n", newAcc.accountNumber);
        return;
    }

    printf("Enter Account Holder Name: ");
    fgets(newAcc.name, sizeof(newAcc.name), stdin);
    newAcc.name[strcspn(newAcc.name, "\n")] = '\0'; // Strip trailing newline

    int typeChoice;
    printf("Select Account Type (1 for Savings, 2 for Current): ");
    if (scanf("%d", &typeChoice) != 1 || (typeChoice != 1 && typeChoice != 2)) {
        printf("Error: Invalid account type selected.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (typeChoice == 1) {
        strcpy(newAcc.accountType, "Savings");
    } else {
        strcpy(newAcc.accountType, "Current");
    }

    printf("Enter Initial Deposit Amount: ");
    if (scanf("%lf", &newAcc.balance) != 1 || newAcc.balance < 0) {
        printf("Error: Initial deposit cannot be negative.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    (*accounts)[*count] = newAcc;
    (*count)++;

    printf("Account created successfully for %s (Acc #%d).\n", newAcc.name, newAcc.accountNumber);
}

// Deposit funds into an existing account
void depositMoney(Account *accounts, int count) {
    int accNum;
    double amount;

    printf("\n--- Deposit Money ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNum) != 1) {
        printf("Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = findAccountIndex(accounts, count, accNum);
    if (idx == -1) {
        printf("Account #%d not found.\n", accNum);
        return;
    }

    printf("Enter Deposit Amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Error: Deposit amount must be greater than zero.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    accounts[idx].balance += amount;
    printf("Deposited %.2f successfully. Updated Balance: %.2f\n", amount, accounts[idx].balance);
}

// Withdraw funds after checking sufficient balance
void withdrawMoney(Account *accounts, int count) {
    int accNum;
    double amount;

    printf("\n--- Withdraw Money ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNum) != 1) {
        printf("Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = findAccountIndex(accounts, count, accNum);
    if (idx == -1) {
        printf("Account #%d not found.\n", accNum);
        return;
    }

    printf("Enter Withdrawal Amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Error: Withdrawal amount must be greater than zero.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (amount > accounts[idx].balance) {
        printf("Transaction Failed: Insufficient balance (Available: %.2f).\n", accounts[idx].balance);
        return;
    }

    accounts[idx].balance -= amount;
    printf("Withdrew %.2f successfully. Remaining Balance: %.2f\n", amount, accounts[idx].balance);
}

// Check balance and details of a specific account
void checkBalance(const Account *accounts, int count) {
    int accNum;

    printf("\n--- Check Balance ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNum) != 1) {
        printf("Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = findAccountIndex(accounts, count, accNum);
    if (idx == -1) {
        printf("Account #%d not found.\n", accNum);
        return;
    }

    printf("\nAccount Number : %d\n", accounts[idx].accountNumber);
    printf("Holder Name    : %s\n", accounts[idx].name);
    printf("Account Type   : %s\n", accounts[idx].accountType);
    printf("Current Balance: %.2f\n", accounts[idx].balance);
}

// Compute Simple Interest (SI = P * R * T / 100) for Savings accounts
void calculateInterest(const Account *accounts, int count) {
    int accNum;
    double rate, timeYears;

    printf("\n--- Simple Interest Calculator ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNum) != 1) {
        printf("Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = findAccountIndex(accounts, count, accNum);
    if (idx == -1) {
        printf("Account #%d not found.\n", accNum);
        return;
    }

    if (strcmp(accounts[idx].accountType, "Savings") != 0) {
        printf("Notice: Interest computation applies only to Savings accounts.\n");
        return;
    }

    printf("Enter Annual Interest Rate (%%): ");
    if (scanf("%lf", &rate) != 1 || rate < 0) {
        printf("Invalid interest rate.\n");
        clearInputBuffer();
        return;
    }

    printf("Enter Time Period (in years): ");
    if (scanf("%lf", &timeYears) != 1 || timeYears <= 0) {
        printf("Invalid time period.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    double principal = accounts[idx].balance;
    double interest = (principal * rate * timeYears) / 100.0;
    double maturityAmount = principal + interest;

    printf("\nPrincipal Balance : %.2f\n", principal);
    printf("Simple Interest   : %.2f\n", interest);
    printf("Projected Total   : %.2f\n", maturityAmount);
}

// Display all registered accounts in a formatted table
void displayAllAccounts(const Account *accounts, int count) {
    if (count == 0) {
        printf("\nNo customer accounts found in the system.\n");
        return;
    }

    printf("\n-----------------------------------------------------------------\n");
    printf("%-12s | %-25s | %-10s | %-12s\n", "Acc No.", "Customer Name", "Type", "Balance");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-12d | %-25s | %-10s | %-12.2f\n",
               accounts[i].accountNumber,
               accounts[i].name,
               accounts[i].accountType,
               accounts[i].balance);
    }
    printf("-----------------------------------------------------------------\n");
}
