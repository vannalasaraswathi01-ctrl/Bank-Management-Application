

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// Bank Account Class
class BankAccount {
private:
    int accountNumber;
    string customerName;
    double balance;

public:
    BankAccount(int number, string name, double amount = 0.0) {
        accountNumber = number;
        customerName = name;
        balance = amount;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful!\n";
        } else {
            cout << "Invalid amount!\n";
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid amount!\n";
        }
        else if (amount > balance) {
            cout << "Insufficient balance!\n";
        }
        else {
            balance -= amount;
            cout << "Withdrawal successful!\n";
        }
    }

    void display() {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nCustomer Name: " << customerName;
        cout << "\nBalance: Rs. "
             << fixed << setprecision(2) << balance << "\n";
    }

    void save(ofstream &file) {
        file << accountNumber << " "
             << quoted(customerName) << " "
             << balance << "\n";
    }
};

// Bank Management System Class
class BankSystem {
private:
    vector<BankAccount> accounts;

    void saveToFile() {
        ofstream file("accounts.txt");

        for (auto &account : accounts) {
            account.save(file);
        }

        file.close();
    }

    void loadFromFile() {
        ifstream file("accounts.txt");

        int number;
        string name;
        double balance;

        while (file >> number >> quoted(name) >> balance) {
            accounts.emplace_back(number, name, balance);
        }

        file.close();
    }

    BankAccount* findAccount(int number) {
        for (auto &account : accounts) {
            if (account.getAccountNumber() == number) {
                return &account;
            }
        }
        return nullptr;
    }

public:
    BankSystem() {
        loadFromFile();
    }

    // Create Account
    void createAccount() {
        string name;

        cout << "Enter customer name: ";
        getline(cin, name);

        if (name.empty()) {
            cout << "Name cannot be empty!\n";
            return;
        }

        int number = 1001;

        for (auto &account : accounts) {
            if (account.getAccountNumber() >= number) {
                number = account.getAccountNumber() + 1;
            }
        }

        accounts.emplace_back(number, name, 0.0);

        saveToFile();

        cout << "\nAccount created successfully!\n";
        cout << "Your account number is: " << number << "\n";
    }

    // Deposit Money
    void depositMoney() {
        int number;
        double amount;

        cout << "Enter account number: ";
        if (!(cin >> number)) {
            cout << "Invalid account number!\n";
            return;
        }

        BankAccount* account = findAccount(number);

        if (account == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        cout << "Enter deposit amount: ";
        if (!(cin >> amount)) {
            cout << "Invalid amount!\n";
            return;
        }

        account->deposit(amount);
        saveToFile();
    }

    // Withdraw Money
    void withdrawMoney() {
        int number;
        double amount;

        cout << "Enter account number: ";
        if (!(cin >> number)) {
            cout << "Invalid account number!\n";
            return;
        }

        BankAccount* account = findAccount(number);

        if (account == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        cout << "Enter withdrawal amount: ";
        if (!(cin >> amount)) {
            cout << "Invalid amount!\n";
            return;
        }

        account->withdraw(amount);
        saveToFile();
    }

    // Check Balance
    void checkBalance() {
        int number;

        cout << "Enter account number: ";
        if (!(cin >> number)) {
            cout << "Invalid account number!\n";
            return;
        }

        BankAccount* account = findAccount(number);

        if (account == nullptr) {
            cout << "Account not found!\n";
        }
        else {
            account->display();
        }
    }

    // Display All Accounts
    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "No accounts available!\n";
            return;
        }

        for (auto &account : accounts) {
            account.display();
            cout << "------------------------\n";
        }
    }

    void run() {
        int choice;

        do {
            cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
            cout << "1. Create Account\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Check Balance\n";
            cout << "5. Display All Accounts\n";
            cout << "6. Exit\n";

            cout << "\nEnter your choice: ";

            if (!(cin >> choice)) {
                cout << "Invalid input!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1:
                    createAccount();
                    break;

                case 2:
                    depositMoney();
                    break;

                case 3:
                    withdrawMoney();
                    break;

                case 4:
                    checkBalance();
                    break;

                case 5:
                    displayAllAccounts();
                    break;

                case 6:
                    cout << "Thank you for using our bank!\n";
                    break;

                default:
                    cout << "Invalid choice! Try again.\n";
            }

        } while (choice != 6);
    }
};

// Main Function
int main() {
    BankSystem bank;
    bank.run();

    return 0;
}
