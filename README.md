# Bank Account Management System Using Structures and Files

**Course:** 26GE005 – Problem Solving Using C (Mini Project)  
**Institution:** Bannari Amman Institute of Technology, Sathyamangalam  
**Course Faculty:** Dr. Ramya R, ASP / CSE  

This C mini project implements a menu-driven **Bank Account Management System** using **structures**, **pointers**, **functions**, and **binary file handling**. Account records (`accounts.dat`) and transaction logs (`transactions.dat`) are stored persistently on disk.

## Project Objectives

- Model bank accounts and transactions cleanly using C `struct` and `typedef`.
- Persist account records and transaction history across program runs using binary file operations (`fopen`, `fread`, `fwrite`, `fseek`, `fclose`).
- Enforce banking validations including unique account numbers, positive amounts, and a minimum balance of **Rs. 500.00**.
- Organize the code into modular files (`bank.h`, `main.c`, `bank_ops.c`, `file_ops.c`) so each operation can be tested independently.

## Menu

| Choice | Operation | Choice | Operation |
| --- | --- | --- | --- |
| 1 | Create New Account | 6 | Transfer Funds |
| 2 | Display All Accounts | 7 | View Transaction History |
| 3 | Search Account by Number | 8 | Close Account |
| 4 | Deposit Money | 9 | Exit |
| 5 | Withdraw Money | | |

## File Structure

```text
bank-account-management-system/
├── bank.h              # Struct definitions (Account, Transaction) & prototypes
├── main.c              # Menu loop & safe input validation helpers
├── bank_ops.c          # Core banking operations & balance rules
├── file_ops.c          # Binary file I/O (accounts.dat & transactions.dat)
├── Makefile            # Build automation
├── README.md           # Project documentation
└── screenshots/        # Sample terminal output screenshots
    ├── 01_create_and_display.png
    ├── 02_deposit_withdraw_transfer.png
    └── 03_history_search_close.png
```

## Build and Run

### Using `gcc` directly
```sh
gcc -Wall -Wextra -std=c11 main.c bank_ops.c file_ops.c -o bank_system
./bank_system
```

### Using `make`
```sh
make
./bank_system
```

## How Structures and Binary Files Work

A `switch` statement inside a `do-while` loop dispatches each menu choice to its function in `bank_ops.c`. Account records are appended to `accounts.dat` with `fwrite`, searched via `fread`, and updated in-place using `fseek` + `fwrite`. Every deposit, withdrawal, transfer, open, and close event is also recorded in `transactions.dat`.

## Output Screenshots

### 1. Account Creation & Display All Accounts
![Account Creation and Display](screenshots/01_create_and_display.png)

### 2. Deposit, Withdrawal & Fund Transfer
![Deposit, Withdraw and Transfer](screenshots/02_deposit_withdraw_transfer.png)

### 3. Search Account, Transaction History & Close Account
![Search, History and Close](screenshots/03_history_search_close.png)

## Future Enhancements

- Add PIN-based user authentication for account operations.
- Support automated monthly interest calculation for Savings accounts.
- Export account statements to CSV or text files.

## Team Members

| No. | Name of the Student | Register Number |
| --- | --- | --- |
| 1 | Ajay Kumar M | [Register No. 1] |
| 2 | [Team Member 2] | [Register No. 2] |
| 3 | [Team Member 3] | [Register No. 3] |
