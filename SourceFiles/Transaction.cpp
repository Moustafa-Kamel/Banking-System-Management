#include "Transaction.h"
using namespace std;
#include <string>
#include <iostream>

Transaction::Transaction(const string &type, double amount, const string &date, int fromAcc, int toAcc)
 : type(type), amount(amount), date(date), fromAccount(fromAcc), toAccount(toAcc) {}

const string &Transaction::getType() const
{
    return type;
}

double Transaction::getAmount() const
{
    return amount;
}

const string &Transaction::getCurrentDate() const
{
    return date;
}

int Transaction::getFromAccount() const
{
    return fromAccount;
}

int Transaction::getToAccount() const
{
    return toAccount;
}

void Transaction::display() const
{
    cout << "[" << date << "] " << type << ": " << amount << " EGP";
    if (fromAccount != -1)
        cout << " | From: " << fromAccount;
    if (toAccount != -1)
        cout << " | To: " << toAccount;
    cout << "\n";
}
