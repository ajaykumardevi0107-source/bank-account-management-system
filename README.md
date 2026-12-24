# Bank Account Management System using Structures and Files

**Course:** 26GE005 – Problem Solving Using C (Mini Project)  
**Institution:** Bannari Amman Institute of Technology, Sathyamangalam  
**Course Faculty:** Dr. Ramya R, ASP / CSE  

---

## Project Description

The **Bank Account Management System** is a modular, menu-driven C application that simulates core banking operations using **structures** and **binary file handling**. Account records (`accounts.dat`) and transaction logs (`transactions.dat`) are persisted on disk so that all balances and histories remain intact across program executions.

### Key Features
- **Create New Account:** Supports Savings and Current accounts with duplicate account number validation and a minimum initial deposit of Rs. 500.00.
- **Display All Accounts:** Lists all active accounts in a formatted table with total active count.
- **Search Account by Number:** Looks up an account and prints a formatted summary using pointers to structures (`const Account *`).
- **Deposit Money:** Validates positive deposit amounts, updates the binary record in-place via `fseek` + `fwrite`, and logs the transaction.
- **Withdraw Money:** Enforces the Rs. 500.00 minimum balance rule before updating the account record.
- **Transfer Funds:** Validates both source and destination accounts, prevents self-transfers, checks minimum balance, and logs both `TRANSFER_OUT` and `TRANSFER_IN` entries.
- **View Transaction History:** Displays the complete audit trail (`OPEN`, `DEPOSIT`, `WITHDRAW`, `TRANSFER_IN`, `TRANSFER_OUT`, `CLOSE`) for any account.
- **Close Account:** Performs logical account closure (`isActive = 0`) while preserving transaction history.

---

## File Structure

```text
bank-account-management-system/
├── bank.h              # Struct definitions (Account, Transaction) & function prototypes
├── main.c              # Menu-driven interface & safe input validation helpers
├── bank_ops.c          # Core banking operations (create, display, search, deposit, withdraw, transfer, history, close)
├── file_ops.c          # Binary file I/O (fopen, fread, fwrite, fseek, fclose)
├── Makefile            # Build configuration
├── README.md           # Project documentation
└── screenshots/        # Sample terminal output screenshots
    ├── 01_create_and_display.png
    ├── 02_deposit_withdraw_transfer.png
    └── 03_history_search_close.png
```

---

## How to Compile and Run

### Using `gcc` directly
```bash
gcc -Wall -Wextra -std=c11 main.c bank_ops.c file_ops.c -o bank_system
./bank_system
```

### Using `make`
```bash
make
./bank_system
```

To clean compiled binaries and data files:
```bash
make clean
```

---

## Output Screenshots

### 1. Account Creation & Display All Accounts
![Account Creation and Display](screenshots/01_create_and_display.png)

### 2. Deposit, Withdrawal & Fund Transfer
![Deposit, Withdraw and Transfer](screenshots/02_deposit_withdraw_transfer.png)

### 3. Search Account, Transaction History & Close Account
![Search, History and Close](screenshots/03_history_search_close.png)

---

## Team Members

| No. | Name of the Student | Register Number |
| --- | ------------------- | --------------- |
| 1   | Ajay Kumar M        | [Register No. 1] |
| 2   | [Team Member 2]     | [Register No. 2] |
| 3   | [Team Member 3]     | [Register No. 3] |
