#include "Account.h"
#include <string>
using namespace std;
#include "Person.h"
#include "Transaction.h"
#include <iostream>
Account::Account(shared_ptr<Person> owner, int accountNumber, double initialBalance, const string &pin, bool active) : owner(owner), accountNumber(accountNumber), balance(initialBalance), pin(pin), active(active)
{
    if (initialBalance < 0)
    {
        balance = 0;
    }
}
void Account::addtransaction(const Transaction &t)
{
    transactionHistory.push_back(t);
}
void Account::displayHistory() const
{
    if (transactionHistory.empty())
    {
        cout << "\nNo transactions yet.\n";
        return;
    }

    cout << "\n══════════════════════════════════════╗\n";
    cout << "        TRANSACTION HISTORY            \n";
    cout << "══════════════════════════════════════╝\n";

    for (const auto &t : transactionHistory)
    {
        t.display(); // ← نفترض إن كلاس Transaction عنده دالة display()
    }

    cout << "══════════════════════════════════════\n\n";
}
bool Account::deposit(double amount)
{
    if (amount <= 0)
    {
        cout << "Invalid deposit amount!" << endl;
        return false;
    }
    else
    {
        balance += amount;
        Transaction t("Deposit", amount, "N/A", -1, accountNumber);
        addtransaction(t);
        cout << "Deposit successful. New balance: " << balance << " EGP" << endl;
        return true;
    }
}

bool Account::withdraw(double amount)
{
    if (amount <= 0)
    {
        cout << "Invalid withdraw amount!" << endl;
        return false;
    }
    if (amount > balance)
    {
        cout << "Insufficient balance!\n";
        return false;
    }
    balance -= amount;
    Transaction t("Withdraw", amount, "N/A", accountNumber, -1);
    addtransaction(t);
    cout << "Withdraw successful. New balance: " << balance << " EGP" << endl;
    return true;
}
int Account::getAccountNumber() const
{
    return accountNumber;
}
double Account::getBalance() const
{
    return balance;
}

const string &Account::getPIN() const
{
    return pin;
}

bool Account::isActive() const
{
    return active;
}
shared_ptr<Person> Account::getOwner() const
{
    return owner;
}

void Account::displayAccount() const
{
    cout << "\n══════════════════════════════════════╗\n";
    cout << "              ACCOUNT INFO               \n";
    cout << "══════════════════════════════════════╝\n";
    if (owner)
    {
        cout << " Owner          : " << owner->getName()
             << " ID: " << owner->getPersonID() << "\n";
    }
    cout << " Account Number : " << accountNumber << "\n";
    cout << " Balance        : " << balance << " EGP\n";
    cout << " Status         : " << (active ? "Active" : "Inactive") << "\n";

    cout << "══════════════════════════════════════\n\n";
}
