#include "bank.h"

/* Check if an active or existing account number already exists in accounts.dat */
int accountExists(int accNo) {
    Account acc;
    long idx;
    return findAccountRecord(accNo, &acc, &idx);
}

/* Search for an account by accountNumber; returns 1 if found, 0 otherwise */
int findAccountRecord(int accNo, Account *outAcc, long *outIndex) {
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (fp == NULL) {
        return 0; /* File does not exist yet */
    }

    Account temp;
    long index = 0;
    while (fread(&temp, sizeof(Account), 1, fp) == 1) {
        if (temp.accountNumber == accNo && temp.isActive == 1) {
            if (outAcc != NULL) {
                *outAcc = temp;
            }
            if (outIndex != NULL) {
                *outIndex = index;
            }
            fclose(fp);
            return 1;
        }
        index++;
    }

    fclose(fp);
    return 0;
}

/* Append a new Account record to accounts.dat */
int appendAccountRecord(const Account *acc) {
    FILE *fp = fopen(ACCOUNTS_FILE, "ab");
    if (fp == NULL) {
        printf("Error: Unable to open %s for writing.\n", ACCOUNTS_FILE);
        return 0;
    }

    size_t written = fwrite(acc, sizeof(Account), 1, fp);
    fclose(fp);

    if (written != 1) {
        printf("Error: Failed to write account record.\n");
        return 0;
    }
    return 1;
}

/* Update an existing Account record at recordIndex in accounts.dat */
int updateAccountRecord(long recordIndex, const Account *acc) {
    FILE *fp = fopen(ACCOUNTS_FILE, "r+b");
    if (fp == NULL) {
        printf("Error: Unable to open %s for updating.\n", ACCOUNTS_FILE);
        return 0;
    }

    if (fseek(fp, recordIndex * (long)sizeof(Account), SEEK_SET) != 0) {
        printf("Error: Failed to seek to account record.\n");
        fclose(fp);
        return 0;
    }

    size_t written = fwrite(acc, sizeof(Account), 1, fp);
    fclose(fp);

    if (written != 1) {
        printf("Error: Failed to update account record.\n");
        return 0;
    }
    return 1;
}

/* Append a transaction entry to transactions.dat */
int logTransaction(int accNo, const char *type, float amount, float balanceAfter) {
    FILE *fp = fopen(TRANSACTIONS_FILE, "ab");
    if (fp == NULL) {
        printf("Warning: Unable to open %s to log transaction.\n", TRANSACTIONS_FILE);
        return 0;
    }

    Transaction txn;
    txn.accountNumber = accNo;
    strncpy(txn.type, type, sizeof(txn.type) - 1);
    txn.type[sizeof(txn.type) - 1] = '\0';
    txn.amount = amount;
    txn.balanceAfter = balanceAfter;

    size_t written = fwrite(&txn, sizeof(Transaction), 1, fp);
    fclose(fp);

    return (written == 1);
}
