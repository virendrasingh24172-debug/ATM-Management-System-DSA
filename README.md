# ATM Management System using DSA (C++)

A menu-driven ATM simulation developed in C++ with a focus on Data Structures and Algorithms (DSA).

## Project modules

1. **Account Creation and Account Details** – create an account with account number, name, PIN and opening balance; view and update account details.
2. **Balance Inquiry and Deposit** – view available balance and deposit cash.
3. **Cash Withdrawal and Balance Validation** – validate available balance, maintain a sample minimum balance and enforce a sample daily withdrawal limit.
4. **Transaction History and Sorting/Searching** – store transactions, display history, sort by date/amount, and search by transaction ID/type.

## Data structures and algorithms used

| DSA concept | Use in project |
|---|---|
| Array | Stores account records (fixed capacity of 100) |
| Singly Linked List | Stores each account's transactions |
| Linear Search | Finds an account by account number and a transaction by ID |
| Bubble Sort | Sorts transactions by amount |
| Insertion Sort | Sorts transactions by date/time |
| Traversal | Displays transaction history and searches linked-list nodes |

## Requirements

- C++ compiler supporting C++11 or later (g++ recommended)
- VS Code or any terminal

## Compile and run

### Windows (PowerShell / VS Code terminal)

```bash
g++ -std=c++11 -Wall -Wextra -o atm main.cpp
.\atm.exe
```

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -o atm main.cpp
./atm
```

## How to test

1. Select `1` to create an account.
2. Enter a fictional name, a 4-digit test PIN and an opening deposit of at least Rs. 500.
3. Note the generated account number.
4. Select `2` and log in.
5. Test balance inquiry, deposit and withdrawal.
6. Add several transactions, then test transaction history, sorting and searching.
7. Exit the program.

## Project limitations

- This is an educational ATM simulation. It is not connected to a real bank or ATM network.
- Accounts are stored in a fixed-size in-memory array and are not retained after the program exits.
- The minimum balance (Rs. 500) and daily withdrawal limit (Rs. 20,000) are sample rules.
- Use only fictional test information. Do not enter real banking PINs or account details.

## Suggested GitHub repository

`ATM-Management-System-DSA`

## Author

Add your name, roll number, college and subject here before submission.
