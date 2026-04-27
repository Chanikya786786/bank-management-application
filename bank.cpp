#include "Bank.h"
#include <fstream>
#include <iomanip>
#include <iostream>

Bank::Bank(const std::string& file) : filename(file) {}

int Bank::findIndex(int accNo) const {
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i].getAccNo() == accNo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Bank::load() {
    accounts.clear();

    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return;
    }

    int accNo;
    std::string name;
    double balance;

    while (inFile >> accNo >> std::quoted(name) >> balance) {
        accounts.emplace_back(accNo, name, balance);
    }
}

void Bank::save() const {
    std::ofstream outFile(filename, std::ios::trunc);
    if (!outFile.is_open()) {
        std::cout << "Error: Could not open file for saving.\n";
        return;
    }

    for (const auto& acc : accounts) {
        outFile << acc.getAccNo() << ' '
                << std::quoted(acc.getName()) << ' '
                << std::fixed << std::setprecision(2) << acc.getBalance() << '\n';
    }
}

bool Bank::createAccount(int accNo, const std::string& name, double initialBalance) {
    if (findIndex(accNo) != -1) {
        return false;
    }

    if (initialBalance < 0) {
        return false;
    }

    accounts.emplace_back(accNo, name, initialBalance);
    save();
    return true;
}

bool Bank::deposit(int accNo, double amount) {
    int index = findIndex(accNo);
    if (index == -1 || amount <= 0) {
        return false;
    }

    accounts[index].deposit(amount);
    save();
    return true;
}

bool Bank::withdraw(int accNo, double amount) {
    int index = findIndex(accNo);
    if (index == -1 || amount <= 0) {
        return false;
    }

    if (!accounts[index].withdraw(amount)) {
        return false;
    }

    save();
    return true;
}

const Account* Bank::search(int accNo) const {
    int index = findIndex(accNo);
    if (index == -1) {
        return nullptr;
    }
    return &accounts[index];
}

void Bank::displayAll() const {
    if (accounts.empty()) {
        std::cout << "\nNo accounts found.\n";
        return;
    }

    for (const auto& acc : accounts) {
        acc.display();
        std::cout << "--------------------------\n";
    }
}