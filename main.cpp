#include <iostream>
#include <limits>
#include "Bank.h"

using namespace std;

int main() {
    Bank bank;
    bank.load();

    int choice;

    do {
        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Balance Check\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        int accNo;
        string name;
        double amount;

        switch (choice) {
        case 1:
            cout << "Enter Account Number: ";
            cin >> accNo;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Initial Balance: ";
            cin >> amount;

            if (bank.createAccount(accNo, name, amount)) {
                cout << "Account created successfully.\n";
            } else {
                cout << "Failed to create account. Account number may already exist or balance is invalid.\n";
            }
            break;

        case 2:
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Deposit Amount: ";
            cin >> amount;

            if (bank.deposit(accNo, amount)) {
                cout << "Deposit successful.\n";
            } else {
                cout << "Deposit failed.\n";
            }
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Withdraw Amount: ";
            cin >> amount;

            if (bank.withdraw(accNo, amount)) {
                cout << "Withdrawal successful.\n";
            } else {
                cout << "Withdrawal failed. Check account number or balance.\n";
            }
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;
            if (const Account* acc = bank.search(accNo)) {
                acc->display();
            } else {
                cout << "Account not found.\n";
            }
            break;

        case 5:
            bank.displayAll();
            break;

        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}