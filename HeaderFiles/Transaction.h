#pragma once
using namespace std;
#include <string>
#include <iostream>


class Transaction
{
private:
    string type;
    double amount;
    string date;
    int fromAccount;
    int toAccount;

public:
    Transaction(const string &type, double amount, const string &date, int fromAcc = -1, int toAcc = -1);
    const string &getType() const;
    double getAmount() const;
    const string &getCurrentDate() const;
    int getFromAccount() const;
    int getToAccount() const;
    void display() const;
};