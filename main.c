#include "bank.h"

/* Clear remaining characters from stdin up to newline */
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/* Safely read an integer from stdin */
int readInt(const char *prompt, int *outValue) {
    printf("%s", prompt);
    if (scanf("%d", outValue) != 1) {
        clearInputBuffer();
        return 0;
    }
    clearInputBuffer();
    return 1;
}

/* Safely read a floating-point value from stdin */
int readFloat(const char *prompt, float *outValue) {
    printf("%s", prompt);
    if (scanf("%f", outValue) != 1) {
        clearInputBuffer();
        return 0;
    }
    clearInputBuffer();
    return 1;
}

/* Safely read a line of text (supports spaces) from stdin */
void readString(const char *prompt, char *buffer, int maxLen) {
    printf("%s", prompt);
    if (fgets(buffer, maxLen, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            clearInputBuffer();
        }
    } else {
        buffer[0] = '\0';
    }
}

static void displayMenu(void) {
    printf("\n========================================\n");
    printf("   BANK ACCOUNT MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf("1. Create New Account\n");
    printf("2. Display All Accounts\n");
    printf("3. Search Account by Number\n");
    printf("4. Deposit Money\n");
    printf("5. Withdraw Money\n");
    printf("6. Transfer Funds\n");
    printf("7. View Transaction History\n");
    printf("8. Close Account\n");
    printf("9. Exit\n");
    printf("========================================\n");
}

int main(void) {
    int choice = 0;

    do {
        displayMenu();
        if (!readInt("Enter your choice (1-9): ", &choice)) {
            printf("Invalid input! Please enter a number between 1 and 9.\n");
            continue;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                displayAllAccounts();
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
                transferFunds();
                break;
            case 7:
                viewTransactionHistory();
                break;
            case 8:
                closeAccount();
                break;
            case 9:
                printf("Thank you for using Bank Account Management System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select an option from 1 to 9.\n");
        }
    } while (choice != 9);

    return 0;
}
