#pragma once
using namespace std;
#include <string>
#include<vector>
#include <memory>
#include "Person.h"
#include "Transaction.h"
class Account 
{
private:
    shared_ptr<Person> owner; // Composition (أفضل من الوراثة)
    vector<Transaction> transactionHistory;
    int accountNumber;
    double balance;
    string pin;
    bool active;

public:
    Account(shared_ptr<Person> owner, int accountNumber, double initialBalance, const string &pin, bool active = true);
    void addtransaction(const Transaction& t);
    void displayHistory() const;
    bool deposit(double amount);
    bool withdraw(double amount);
    int getAccountNumber() const;
    double getBalance() const;
    const string &getPIN() const;
    bool isActive() const;
    shared_ptr<Person> getOwner() const;
    void displayAccount() const;
};