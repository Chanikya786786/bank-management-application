#include "Account.h"
#include <iomanip>

Account::Account() : accNo(0), name(""), balance(0.0) {}

Account::Account(int accNo, const std::string& name, double balance)
    : accNo(accNo), name(name), balance(balance) {}

int Account::getAccNo() const {
    return accNo;
}

std::string Account::getName() const {
    return name;
}

double Account::getBalance() const {
    return balance;
}

void Account::setName(const std::string& newName) {
    name = newName;
}

void Account::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

bool Account::withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        return true;
    }
    return false;
}

void Account::display() const {
    std::cout << "\nAccount Number : " << accNo;
    std::cout << "\nName           : " << name;
    std::cout << "\nBalance        : " << std::fixed << std::setprecision(2) << balance << "\n";
}