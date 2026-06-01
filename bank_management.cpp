#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

struct Transaction {
    string type;
    double amount;
    double balanceAfter;
};

class Account {
private:
    int    accNumber;
    string holderName;
    string phone;
    string pin;
    double balance;
    vector<Transaction> history;

public:
    Account() {}

    Account(int accNo, string name, string ph, string p, double initDeposit) {
        accNumber  = accNo;
        holderName = name;
        phone      = ph;
        pin        = p;
        balance    = initDeposit;

        Transaction t;
        t.type         = "Deposit";
        t.amount       = initDeposit;
        t.balanceAfter = balance;
        history.push_back(t);
    }

    int    getAccNumber()       { return accNumber; }
    string getHolderName()      { return holderName; }
    string getPhone()           { return phone; }
    double getBalance()         { return balance; }
    bool   checkPin(string p)   { return pin == p; }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "  Invalid amount!\n";
            return;
        }
        balance += amount;
        Transaction t;
        t.type         = "Deposit";
        t.amount       = amount;
        t.balanceAfter = balance;
        history.push_back(t);
        cout << "  Rs." << fixed << setprecision(2) << amount << " deposited successfully!\n";
        cout << "  New Balance: Rs." << balance << "\n";
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "  Invalid amount!\n";
            return;
        }
        if (amount > balance) {
            cout << "  Insufficient balance! Available: Rs." << fixed << setprecision(2) << balance << "\n";
            return;
        }
        balance -= amount;
        Transaction t;
        t.type         = "Withdrawal";
        t.amount       = amount;
        t.balanceAfter = balance;
        history.push_back(t);
        cout << "  Rs." << fixed << setprecision(2) << amount << " withdrawn successfully!\n";
        cout << "  Remaining Balance: Rs." << balance << "\n";
    }

    void checkBalance() {
        cout << "\n  Current Balance: Rs." << fixed << setprecision(2) << balance << "\n";
    }

    void showStatement() {
        if (history.empty()) {
            cout << "  No transactions yet.\n";
            return;
        }
        int start = max(0, (int)history.size() - 5);
        cout << "\n  --- Last " << history.size() - start << " Transactions ---\n";
        cout << "  " << left << setw(14) << "Type"
                              << setw(12) << "Amount"
                              << "Balance\n";
        cout << "  " << string(40, '-') << "\n";
        for (int i = start; i < (int)history.size(); i++) {
            cout << "  " << left << setw(14) << history[i].type
                         << "Rs." << setw(9) << fixed << setprecision(2) << history[i].amount
                         << "Rs." << history[i].balanceAfter << "\n";
        }
    }

    void showDetails() {
        cout << "\n  +---------------------------------+\n";
        cout << "  |       ACCOUNT DETAILS           |\n";
        cout << "  +---------------------------------+\n";
        cout << "  Account No : " << accNumber   << "\n";
        cout << "  Name       : " << holderName  << "\n";
        cout << "  Phone      : " << phone       << "\n";
        cout << "  Balance    : Rs." << fixed << setprecision(2) << balance << "\n";
        cout << "  +---------------------------------+\n";
    }
};

class Bank {
private:
    vector<Account> accounts;
    int nextAccNo = 1001;

    int findAccount(int accNo) {
        for (int i = 0; i < (int)accounts.size(); i++)
            if (accounts[i].getAccNumber() == accNo)
                return i;
        return -1;
    }

public:
    void createAccount() {
        string name, phone, pin, confirm;
        double initDeposit;

        cout << "\n  === Create New Account ===\n";
        cout << "  Enter Full Name   : ";
        cin.ignore();
        getline(cin, name);

        cout << "  Enter Phone No    : ";
        getline(cin, phone);

        cout << "  Set 4-digit PIN   : ";
        getline(cin, pin);
        if (pin.length() != 4) {
            cout << "  PIN must be exactly 4 digits!\n";
            return;
        }

        cout << "  Confirm PIN       : ";
        getline(cin, confirm);
        if (pin != confirm) {
            cout << "  PINs do not match!\n";
            return;
        }

        cout << "  Initial Deposit   : Rs.";
        cin >> initDeposit;
        if (initDeposit < 500) {
            cout << "  Minimum initial deposit is Rs.500\n";
            return;
        }

        accounts.push_back(Account(nextAccNo, name, phone, pin, initDeposit));

        cout << "\n  Account Created Successfully!\n";
        cout << "  Your Account Number is: " << nextAccNo << "\n";
        nextAccNo++;
    }

    void login() {
        int accNo;
        string pin;

        cout << "\n  === Login ===\n";
        cout << "  Enter Account Number: ";
        cin >> accNo;

        int idx = findAccount(accNo);
        if (idx == -1) {
            cout << "  Account not found!\n";
            return;
        }

        cout << "  Enter PIN           : ";
        cin.ignore();
        getline(cin, pin);

        if (!accounts[idx].checkPin(pin)) {
            cout << "  Incorrect PIN!\n";
            return;
        }

        cout << "\n  Welcome, " << accounts[idx].getHolderName() << "!\n";

        int choice;
        do {
            cout << "\n  ----- Account Menu -----\n";
            cout << "  1. Check Balance\n";
            cout << "  2. Deposit\n";
            cout << "  3. Withdraw\n";
            cout << "  4. Mini Statement\n";
            cout << "  5. Account Details\n";
            cout << "  0. Logout\n";
            cout << "  Choice: ";
            cin >> choice;

            double amount;
            switch (choice) {
                case 1: accounts[idx].checkBalance();          break;
                case 2:
                    cout << "  Enter amount: Rs.";
                    cin >> amount;
                    accounts[idx].deposit(amount);
                    break;
                case 3:
                    cout << "  Enter amount: Rs.";
                    cin >> amount;
                    accounts[idx].withdraw(amount);
                    break;
                case 4: accounts[idx].showStatement();         break;
                case 5: accounts[idx].showDetails();           break;
                case 0: cout << "  Logged out.\n";             break;
                default: cout << "  Invalid choice!\n";
            }
        } while (choice != 0);
    }

    void viewAllAccounts() {
        string adminPin;
        cout << "\n  Enter Admin Password: ";
        cin.ignore();
        getline(cin, adminPin);

        if (adminPin != "admin123") {
            cout << "  Access Denied!\n";
            return;
        }

        if (accounts.empty()) {
            cout << "  No accounts found.\n";
            return;
        }

        cout << "\n  === All Accounts ===\n";
        cout << "  " << left << setw(10) << "Acc No"
                              << setw(22) << "Name"
                              << setw(14) << "Phone"
                              << "Balance\n";
        cout << "  " << string(58, '-') << "\n";
        for (int i = 0; i < (int)accounts.size(); i++) {
            cout << "  " << left << setw(10) << accounts[i].getAccNumber()
                         << setw(22) << accounts[i].getHolderName()
                         << setw(14) << accounts[i].getPhone()
                         << "Rs." << fixed << setprecision(2) << accounts[i].getBalance() << "\n";
        }
        cout << "  Total Accounts: " << accounts.size() << "\n";
    }
};

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n  ====================================\n";
        cout << "       WELCOME TO C++ BANK\n";
        cout << "  ====================================\n";
        cout << "  1. Create New Account\n";
        cout << "  2. Login\n";
        cout << "  3. Admin - View All Accounts\n";
        cout << "  0. Exit\n";
        cout << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: bank.createAccount();   break;
            case 2: bank.login();           break;
            case 3: bank.viewAllAccounts(); break;
            case 0: cout << "\n  Thank you for banking with us!\n\n"; break;
            default: cout << "  Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
