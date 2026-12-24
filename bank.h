#ifndef BANK_H
#define BANK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ACCOUNTS_FILE "accounts.dat"
#define TRANSACTIONS_FILE "transactions.dat"
#define MAX_NAME_LEN 50
#define MAX_TYPE_LEN 15
#define MIN_BALANCE 500.0f

/* Structure to store a bank account record */
typedef struct {
    int accountNumber;
    char holderName[MAX_NAME_LEN];
    char accountType[MAX_TYPE_LEN]; /* "Savings" or "Current" */
    float balance;
    int isActive; /* 1 = Active, 0 = Closed */
} Account;

/* Structure to store a transaction record */
typedef struct {
    int accountNumber;
    char type[20]; /* "DEPOSIT", "WITHDRAW", "TRANSFER_IN", "TRANSFER_OUT", "OPEN" */
    float amount;
    float balanceAfter;
} Transaction;

/* Input utility functions */
void clearInputBuffer(void);
int readInt(const char *prompt, int *outValue);
int readFloat(const char *prompt, float *outValue);
void readString(const char *prompt, char *buffer, int maxLen);

/* File handling operations (file_ops.c) */
int accountExists(int accNo);
int findAccountRecord(int accNo, Account *outAcc, long *outIndex);
int appendAccountRecord(const Account *acc);
int updateAccountRecord(long recordIndex, const Account *acc);
int logTransaction(int accNo, const char *type, float amount, float balanceAfter);

/* Core banking operations (bank_ops.c) */
void printAccountDetails(const Account *acc);
void createAccount(void);
void displayAllAccounts(void);
void searchAccount(void);
void depositMoney(void);
void withdrawMoney(void);
void transferFunds(void);
void viewTransactionHistory(void);
void closeAccount(void);

#endif /* BANK_H */
