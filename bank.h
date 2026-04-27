#ifndef BANK_H
#define BANK_H

#include "Account.h"
#include <vector>
#include <string>

class Bank {
private:
    std::vector<Account> accounts;
    std::string filename;

    int findIndex(int accNo) const;

public:
    Bank(const std::string& file = "accounts.txt");

    void load();
    void save() const;

    bool createAccount(int accNo, const std::string& name, double initialBalance);
    bool deposit(int accNo, double amount);
    bool withdraw(int accNo, double amount);

    const Account* search(int accNo) const;
    void displayAll() const;
};

#endif