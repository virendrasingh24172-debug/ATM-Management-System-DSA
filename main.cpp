#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <ctime>
#include <algorithm>
using namespace std;

// Transaction node: transactions are stored in a singly linked list.
struct Transaction {
    int id;
    string type;
    double amount;
    string dateTime;
    Transaction* next;

    Transaction(int transactionId, const string& transactionType,
                double value, const string& date)
        : id(transactionId), type(transactionType), amount(value),
          dateTime(date), next(nullptr) {}
};

// Account data is stored in a fixed-size array.
struct Account {
    long long accountNumber;
    string name;
    string pin;
    double balance;
    double withdrawnToday;
    string withdrawalDate;
    int nextTransactionId;
    Transaction* transactionHead;

    Account() : accountNumber(0), balance(0), withdrawnToday(0),
                nextTransactionId(1), transactionHead(nullptr) {}
};

class ATMManagementSystem {
private:
    static const int MAX_ACCOUNTS = 100;
    static const double MIN_BALANCE;
    static const double DAILY_LIMIT;

    Account accounts[MAX_ACCOUNTS];
    int accountCount;
    long long nextAccountNumber;

    string currentDate() const {
        time_t now = time(nullptr);
        tm* local = localtime(&now);
        char buffer[16];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", local);
        return buffer;
    }

    string currentDateTime() const {
        time_t now = time(nullptr);
        tm* local = localtime(&now);
        char buffer[24];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
        return buffer;
    }

    void resetDailyWithdrawal(Account& account) {
        string today = currentDate();
        if (account.withdrawalDate != today) {
            account.withdrawalDate = today;
            account.withdrawnToday = 0;
        }
    }

    int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) return value;
            cout << "Invalid input. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    double readPositiveAmount(const string& prompt) {
        double amount;
        while (true) {
            cout << prompt;
            if (cin >> amount && amount > 0) return amount;
            cout << "Enter a positive amount: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    string readLine(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin >> ws, value);
        return value;
    }

    int findAccountIndex(long long number) const {
        // Linear search through the account array.
        for (int i = 0; i < accountCount; ++i) {
            if (accounts[i].accountNumber == number) return i;
        }
        return -1;
    }

    void addTransaction(Account& account, const string& type, double amount) {
        Transaction* node = new Transaction(
            account.nextTransactionId++, type, amount, currentDateTime());

        // Insert at the beginning of the linked list: O(1).
        node->next = account.transactionHead;
        account.transactionHead = node;
    }

    void displayTransaction(const Transaction* t) const {
        cout << left << setw(8) << t->id << setw(16) << t->type
             << "Rs. " << setw(12) << fixed << setprecision(2)
             << t->amount << t->dateTime << '\n';
    }

    int countTransactions(const Account& account) const {
        int count = 0;
        const Transaction* current = account.transactionHead;
        while (current) {
            ++count;
            current = current->next;
        }
        return count;
    }

    // Copy linked-list nodes into an array to apply sorting algorithms.
    Transaction** transactionArray(Account& account, int& count) const {
        count = countTransactions(account);
        if (count == 0) return nullptr;

        Transaction** items = new Transaction*[count];
        Transaction* current = account.transactionHead;
        for (int i = 0; i < count; ++i) {
            items[i] = current;
            current = current->next;
        }
        return items;
    }

    void showSorted(Transaction** items, int count) const {
        cout << left << setw(8) << "ID" << setw(16) << "Type"
             << setw(17) << "Amount" << "Date & Time\n";
        for (int i = 0; i < count; ++i) displayTransaction(items[i]);
    }

    void createAccount() {
        if (accountCount >= MAX_ACCOUNTS) {
            cout << "Account storage is full.\n";
            return;
        }

        string name = readLine("Account holder name: ");
        string pin = readLine("Set a 4-digit test PIN: ");
        if (pin.size() != 4 ||
            !all_of(pin.begin(), pin.end(), [](unsigned char c) { return isdigit(c); })) {
            cout << "PIN must contain exactly 4 digits.\n";
            return;
        }

        double initial = readPositiveAmount("Initial deposit (minimum Rs. 500): Rs. ");
        if (initial < MIN_BALANCE) {
            cout << "Initial deposit must be at least Rs. 500.\n";
            return;
        }

        Account& a = accounts[accountCount++];
        a.accountNumber = nextAccountNumber++;
        a.name = name;
        a.pin = pin;
        a.balance = initial;
        a.withdrawalDate = currentDate();
        a.withdrawnToday = 0;
        a.nextTransactionId = 1;
        a.transactionHead = nullptr;
        addTransaction(a, "Deposit", initial);

        cout << "\nAccount created successfully!\n";
        cout << "Your account number: " << a.accountNumber << '\n';
    }

    Account* login() {
        long long number;
        cout << "Enter account number: ";
        if (!(cin >> number)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid account number.\n";
            return nullptr;
        }
        string pin = readLine("Enter 4-digit PIN: ");

        int index = findAccountIndex(number);
        if (index == -1 || accounts[index].pin != pin) {
            cout << "Invalid account number or PIN.\n";
            return nullptr;
        }
        return &accounts[index];
    }

    void showAccountDetails(const Account& a) const {
        cout << "\n--- ACCOUNT DETAILS ---\n";
        cout << "Account Number: " << a.accountNumber << '\n';
        cout << "Account Holder: " << a.name << '\n';
        cout << "Balance: Rs. " << fixed << setprecision(2) << a.balance << '\n';
    }

    void updateAccount(Account& a) {
        string name = readLine("Enter new name (or current name to keep): ");
        string pin = readLine("Enter new 4-digit PIN (or current PIN to keep): ");
        if (!pin.empty() && (pin.size() != 4 ||
            !all_of(pin.begin(), pin.end(), [](unsigned char c) { return isdigit(c); }))) {
            cout << "PIN must contain exactly 4 digits. Update cancelled.\n";
            return;
        }
        if (!name.empty()) a.name = name;
        if (!pin.empty()) a.pin = pin;
        cout << "Account details updated.\n";
    }

    void deposit(Account& a) {
        double amount = readPositiveAmount("Enter deposit amount: Rs. ");
        a.balance += amount;
        addTransaction(a, "Deposit", amount);
        cout << "Deposit successful. New balance: Rs. " << a.balance << '\n';
    }

    void withdraw(Account& a) {
        resetDailyWithdrawal(a);
        double amount = readPositiveAmount("Enter withdrawal amount: Rs. ");

        if (amount > a.balance - MIN_BALANCE) {
            cout << "Insufficient funds. Maintain minimum balance Rs. "
                 << MIN_BALANCE << ".\n";
            return;
        }
        if (a.withdrawnToday + amount > DAILY_LIMIT) {
            cout << "Daily withdrawal limit of Rs. " << DAILY_LIMIT << " exceeded.\n";
            return;
        }

        a.balance -= amount;
        a.withdrawnToday += amount;
        addTransaction(a, "Withdrawal", amount);
        cout << "Withdrawal successful. Remaining balance: Rs. " << a.balance << '\n';
    }

    void showHistory(const Account& a) const {
        if (!a.transactionHead) {
            cout << "No transactions found.\n";
            return;
        }
        cout << "\n--- TRANSACTION HISTORY (newest first) ---\n";
        cout << left << setw(8) << "ID" << setw(16) << "Type"
             << setw(17) << "Amount" << "Date & Time\n";
        const Transaction* current = a.transactionHead;
        while (current) {
            displayTransaction(current);
            current = current->next;
        }
    }

    void sortByAmount(Account& a) const {
        int n = 0;
        Transaction** items = transactionArray(a, n);
        if (n == 0) { cout << "No transactions to sort.\n"; return; }

        // Bubble sort by amount (ascending).
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - i - 1; ++j) {
                if (items[j]->amount > items[j + 1]->amount)
                    swap(items[j], items[j + 1]);
            }
        }
        cout << "\nTransactions sorted by amount (Bubble Sort):\n";
        showSorted(items, n);
        delete[] items;
    }

    void sortByDate(Account& a) const {
        int n = 0;
        Transaction** items = transactionArray(a, n);
        if (n == 0) { cout << "No transactions to sort.\n"; return; }

        // Insertion sort by date-time text (ascending).
        for (int i = 1; i < n; ++i) {
            Transaction* key = items[i];
            int j = i - 1;
            while (j >= 0 && items[j]->dateTime > key->dateTime) {
                items[j + 1] = items[j];
                --j;
            }
            items[j + 1] = key;
        }
        cout << "\nTransactions sorted by date (Insertion Sort):\n";
        showSorted(items, n);
        delete[] items;
    }

    void searchById(const Account& a, int id) const {
        // Linear search in the linked list by transaction ID.
        const Transaction* current = a.transactionHead;
        while (current) {
            if (current->id == id) {
                cout << "\nTransaction found:\n";
                displayTransaction(current);
                return;
            }
            current = current->next;
        }
        cout << "Transaction ID not found.\n";
    }

    void searchByType(const Account& a, const string& type) const {
        bool found = false;
        const Transaction* current = a.transactionHead;
        while (current) {
            if (current->type == type) {
                if (!found) {
                    cout << "\nMatching transactions:\n";
                    cout << left << setw(8) << "ID" << setw(16) << "Type"
                         << setw(17) << "Amount" << "Date & Time\n";
                }
                displayTransaction(current);
                found = true;
            }
            current = current->next;
        }
        if (!found) cout << "No transactions found for that type.\n";
    }

    void accountMenu(Account& a) {
        int choice;
        do {
            cout << "\n========== ATM ACCOUNT MENU ==========\n"
                 << "1. View account details\n"
                 << "2. Balance inquiry\n"
                 << "3. Deposit cash\n"
                 << "4. Cash withdrawal\n"
                 << "5. Transaction history\n"
                 << "6. Sort transactions by date (Insertion Sort)\n"
                 << "7. Sort transactions by amount (Bubble Sort)\n"
                 << "8. Search transaction by ID (Linear Search)\n"
                 << "9. Search transactions by type\n"
                 << "10. Update account details/PIN\n"
                 << "0. Logout\n";
            choice = readInt("Enter choice: ");

            switch (choice) {
                case 1: showAccountDetails(a); break;
                case 2: cout << "Available balance: Rs. " << fixed << setprecision(2) << a.balance << '\n'; break;
                case 3: deposit(a); break;
                case 4: withdraw(a); break;
                case 5: showHistory(a); break;
                case 6: sortByDate(a); break;
                case 7: sortByAmount(a); break;
                case 8: searchById(a, readInt("Enter transaction ID: ")); break;
                case 9: searchByType(a, readLine("Enter type (Deposit/Withdrawal): ")); break;
                case 10: updateAccount(a); break;
                case 0: cout << "Logged out successfully.\n"; break;
                default: cout << "Invalid choice.\n";
            }
            if (choice != 0) {
                cout << "\nPress Enter to continue...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
            }
        } while (choice != 0);
    }

    void freeTransactions() {
        for (int i = 0; i < accountCount; ++i) {
            Transaction* current = accounts[i].transactionHead;
            while (current) {
                Transaction* next = current->next;
                delete current;
                current = next;
            }
            accounts[i].transactionHead = nullptr;
        }
    }

public:
    ATMManagementSystem() : accountCount(0), nextAccountNumber(1000000001LL) {}
    ~ATMManagementSystem() { freeTransactions(); }

    void run() {
        int choice;
        do {
            cout << "\n====================================\n"
                 << "       ATM MANAGEMENT SYSTEM (DSA)\n"
                 << "====================================\n"
                 << "1. Create account\n"
                 << "2. Login to account\n"
                 << "0. Exit\n";
            choice = readInt("Enter choice: ");

            switch (choice) {
                case 1: createAccount(); break;
                case 2: {
                    Account* a = login();
                    if (a) accountMenu(*a);
                    break;
                }
                case 0: cout << "Thank you for using the ATM simulation.\n"; break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }
};

const double ATMManagementSystem::MIN_BALANCE = 500.0;
const double ATMManagementSystem::DAILY_LIMIT = 20000.0;

int main() {
    ATMManagementSystem atm;
    atm.run();
    return 0;
}
