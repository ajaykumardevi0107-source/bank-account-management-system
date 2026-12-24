#include "bank.h"

/* Print formatted details of a single account using a pointer to Account */
void printAccountDetails(const Account *acc) {
    if (acc == NULL) {
        return;
    }
    printf("\n----------------------------------------\n");
    printf("          ACCOUNT SUMMARY\n");
    printf("----------------------------------------\n");
    printf("Account Number : %d\n", acc->accountNumber);
    printf("Account Holder : %s\n", acc->holderName);
    printf("Account Type   : %s\n", acc->accountType);
    printf("Current Balance: Rs. %.2f\n", acc->balance);
    printf("Status         : %s\n", acc->isActive ? "Active" : "Closed");
    printf("----------------------------------------\n");
}

/* Create a new bank account with validation */
void createAccount(void) {
    Account newAcc;
    int typeChoice = 0;

    printf("\n--- Create New Bank Account ---\n");
    if (!readInt("Enter Account Number (positive integer): ", &newAcc.accountNumber) ||
        newAcc.accountNumber <= 0) {
        printf("Invalid account number. Must be a positive integer.\n");
        return;
    }

    if (accountExists(newAcc.accountNumber)) {
        printf("Error: Account number %d already exists.\n", newAcc.accountNumber);
        return;
    }

    readString("Enter Account Holder Name: ", newAcc.holderName, MAX_NAME_LEN);
    if (strlen(newAcc.holderName) == 0) {
        printf("Error: Account holder name cannot be empty.\n");
        return;
    }

    printf("Select Account Type:\n  1. Savings\n  2. Current\n");
    if (!readInt("Enter choice (1 or 2): ", &typeChoice) ||
        (typeChoice != 1 && typeChoice != 2)) {
        printf("Invalid account type selection.\n");
        return;
    }
    strcpy(newAcc.accountType, (typeChoice == 1) ? "Savings" : "Current");

    if (!readFloat("Enter Initial Deposit (Min Rs. 500.00): ", &newAcc.balance) ||
        newAcc.balance < MIN_BALANCE) {
        printf("Error: Initial deposit must be at least Rs. %.2f.\n", MIN_BALANCE);
        return;
    }

    newAcc.isActive = 1;

    if (appendAccountRecord(&newAcc)) {
        logTransaction(newAcc.accountNumber, "OPEN", newAcc.balance, newAcc.balance);
        printf("Account created successfully!\n");
        printAccountDetails(&newAcc);
    }
}

/* Display all active accounts in a formatted table */
void displayAllAccounts(void) {
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (fp == NULL) {
        printf("\nNo account records found.\n");
        return;
    }

    Account acc;
    int count = 0;

    printf("\n====================================================================\n");
    printf("%-10s %-24s %-12s %15s\n", "Acc No", "Holder Name", "Type", "Balance (Rs.)");
    printf("====================================================================\n");

    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.isActive == 1) {
            printf("%-10d %-24s %-12s %15.2f\n",
                   acc.accountNumber, acc.holderName, acc.accountType, acc.balance);
            count++;
        }
    }

    fclose(fp);

    if (count == 0) {
        printf("No active accounts to display.\n");
    }
    printf("====================================================================\n");
    printf("Total Active Accounts: %d\n", count);
}

/* Search for an account by account number and display its details */
void searchAccount(void) {
    int accNo;
    Account acc;
    long idx;

    printf("\n--- Search Bank Account ---\n");
    if (!readInt("Enter Account Number: ", &accNo) || accNo <= 0) {
        printf("Invalid account number.\n");
        return;
    }

    if (findAccountRecord(accNo, &acc, &idx)) {
        printAccountDetails(&acc);
    } else {
        printf("Account %d not found or is closed.\n", accNo);
    }
}

/* Deposit money into an existing active account */
void depositMoney(void) {
    int accNo;
    float amount;
    Account acc;
    long idx;

    printf("\n--- Deposit Money ---\n");
    if (!readInt("Enter Account Number: ", &accNo) || accNo <= 0) {
        printf("Invalid account number.\n");
        return;
    }

    if (!findAccountRecord(accNo, &acc, &idx)) {
        printf("Account %d not found or is closed.\n", accNo);
        return;
    }

    if (!readFloat("Enter Deposit Amount (Rs.): ", &amount) || amount <= 0.0f) {
        printf("Error: Deposit amount must be greater than zero.\n");
        return;
    }

    acc.balance += amount;
    if (updateAccountRecord(idx, &acc)) {
        logTransaction(acc.accountNumber, "DEPOSIT", amount, acc.balance);
        printf("Deposit successful! Updated Balance: Rs. %.2f\n", acc.balance);
    }
}

/* Withdraw money from an existing active account while maintaining minimum balance */
void withdrawMoney(void) {
    int accNo;
    float amount;
    Account acc;
    long idx;

    printf("\n--- Withdraw Money ---\n");
    if (!readInt("Enter Account Number: ", &accNo) || accNo <= 0) {
        printf("Invalid account number.\n");
        return;
    }

    if (!findAccountRecord(accNo, &acc, &idx)) {
        printf("Account %d not found or is closed.\n", accNo);
        return;
    }

    if (!readFloat("Enter Withdrawal Amount (Rs.): ", &amount) || amount <= 0.0f) {
        printf("Error: Withdrawal amount must be greater than zero.\n");
        return;
    }

    if (acc.balance - amount < MIN_BALANCE) {
        printf("Error: Insufficient funds. Minimum balance of Rs. %.2f must be maintained.\n",
               MIN_BALANCE);
        printf("Current Balance: Rs. %.2f\n", acc.balance);
        return;
    }

    acc.balance -= amount;
    if (updateAccountRecord(idx, &acc)) {
        logTransaction(acc.accountNumber, "WITHDRAW", amount, acc.balance);
        printf("Withdrawal successful! Updated Balance: Rs. %.2f\n", acc.balance);
    }
}

/* Transfer funds between two active accounts */
void transferFunds(void) {
    int fromAccNo, toAccNo;
    float amount;
    Account fromAcc, toAcc;
    long fromIdx, toIdx;

    printf("\n--- Transfer Funds ---\n");
    if (!readInt("Enter Source Account Number: ", &fromAccNo) || fromAccNo <= 0) {
        printf("Invalid source account number.\n");
        return;
    }
    if (!findAccountRecord(fromAccNo, &fromAcc, &fromIdx)) {
        printf("Source account %d not found or is closed.\n", fromAccNo);
        return;
    }

    if (!readInt("Enter Destination Account Number: ", &toAccNo) || toAccNo <= 0) {
        printf("Invalid destination account number.\n");
        return;
    }
    if (fromAccNo == toAccNo) {
        printf("Error: Source and destination accounts cannot be the same.\n");
        return;
    }
    if (!findAccountRecord(toAccNo, &toAcc, &toIdx)) {
        printf("Destination account %d not found or is closed.\n", toAccNo);
        return;
    }

    if (!readFloat("Enter Transfer Amount (Rs.): ", &amount) || amount <= 0.0f) {
        printf("Error: Transfer amount must be greater than zero.\n");
        return;
    }

    if (fromAcc.balance - amount < MIN_BALANCE) {
        printf("Error: Insufficient funds in source account. Minimum balance of Rs. %.2f required.\n",
               MIN_BALANCE);
        return;
    }

    fromAcc.balance -= amount;
    toAcc.balance += amount;

    if (updateAccountRecord(fromIdx, &fromAcc) && updateAccountRecord(toIdx, &toAcc)) {
        logTransaction(fromAcc.accountNumber, "TRANSFER_OUT", amount, fromAcc.balance);
        logTransaction(toAcc.accountNumber, "TRANSFER_IN", amount, toAcc.balance);
        printf("Transfer of Rs. %.2f from Account %d to Account %d successful!\n",
               amount, fromAccNo, toAccNo);
        printf("Source Account New Balance: Rs. %.2f\n", fromAcc.balance);
    }
}

/* View transaction history for a specific account */
void viewTransactionHistory(void) {
    int accNo;
    printf("\n--- Transaction History ---\n");
    if (!readInt("Enter Account Number: ", &accNo) || accNo <= 0) {
        printf("Invalid account number.\n");
        return;
    }

    FILE *fp = fopen(TRANSACTIONS_FILE, "rb");
    if (fp == NULL) {
        printf("No transaction records found.\n");
        return;
    }

    Transaction txn;
    int count = 0;

    printf("\n=========================================================\n");
    printf("%-8s %-15s %14s %16s\n", "Acc No", "Type", "Amount (Rs.)", "Balance After");
    printf("=========================================================\n");

    while (fread(&txn, sizeof(Transaction), 1, fp) == 1) {
        if (txn.accountNumber == accNo) {
            printf("%-8d %-15s %14.2f %16.2f\n",
                   txn.accountNumber, txn.type, txn.amount, txn.balanceAfter);
            count++;
        }
    }

    fclose(fp);

    if (count == 0) {
        printf("No transactions found for Account %d.\n", accNo);
    }
    printf("=========================================================\n");
}

/* Close an active account (logical deletion by setting isActive = 0) */
void closeAccount(void) {
    int accNo;
    Account acc;
    long idx;

    printf("\n--- Close Bank Account ---\n");
    if (!readInt("Enter Account Number to close: ", &accNo) || accNo <= 0) {
        printf("Invalid account number.\n");
        return;
    }

    if (!findAccountRecord(accNo, &acc, &idx)) {
        printf("Account %d not found or already closed.\n", accNo);
        return;
    }

    acc.isActive = 0;
    if (updateAccountRecord(idx, &acc)) {
        logTransaction(acc.accountNumber, "CLOSE", acc.balance, 0.0f);
        printf("Account %d (%s) has been closed successfully.\n",
               acc.accountNumber, acc.holderName);
    }
}
