#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <iostream>

class Account {
private:
    int accNo;
    std::string name;
    double balance;

public:
    Account();
    Account(int accNo, const std::string& name, double balance);

    int getAccNo() const;
    std::string getName() const;
    double getBalance() const;

    void setName(const std::string& newName);
    void deposit(double amount);
    bool withdraw(double amount);
    void display() const;
};

#endif