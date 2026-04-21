#include "Account.h"
#include "User.h"
#include <string>
#include <vector>
#include "Bank.h"
#include "Person.h"
#include <iostream>

using namespace std;

Bank::Bank(const string &bankName) : bankName(bankName) {}

const vector<shared_ptr<Account>> &Bank::getAccounts() const
{
    return accounts;
}

const vector<shared_ptr<User>> &Bank::getUsers() const
{
    return users;
}

void Bank::addUser(shared_ptr<User> user)
{
    if (!user)
    {
        cout << "Error: Cannot add null user!\n";
        return;
    }
    users.push_back(user);
    cout << "User added successfully!\n";
}

shared_ptr<User> Bank::findUserByID(const string &personID) const
{
    if (personID.empty())
    {
        return nullptr;
    }
    for (const auto &u : users)
    {
        if (u->getPersonID() == personID)
            return u;
    }
    return nullptr;
}

bool Bank::createAccount(shared_ptr<Person> owner, int accountNumber, double initialBalance, const string &pin)
{
    if (!owner)
    {
        cout << "Invalid account data!\n";
        return false;
    }
    for (const auto &a : accounts)
    {
        if (a && a->getAccountNumber() == accountNumber)
        {
            cout << "Account number already exists!\n";
            return false;
        }
    }
    accounts.push_back(make_shared<Account>(owner, accountNumber, initialBalance, pin));
    cout << "Account created successfully!" << endl;
    return true;
}

shared_ptr<Account> Bank::findAccountByNumber(int accountNumber) const
{
    for (const auto &a : accounts)
    {
        if (a->getAccountNumber() == accountNumber)
        {
            return a;
        }
    }
    return nullptr;
}

void Bank::displayAllAccounts() const
{

    if (accounts.empty())
    {
        cout << "No Accounts In The System.\n";
        return;
    }
    cout << "\n══════════════════════════════════════╗\n";
    cout << "         ALL BANK ACCOUNTS            \n";
    cout << "══════════════════════════════════════╝\n\n";

    for (const auto &a : accounts)
    {
        auto owner = a->getOwner();
        if (owner)
        {
            cout << "  Owner          : " << owner->getName()
                 << "  ID: " << owner->getPersonID() << "\n";
        }
        cout << "  Account Number: " << a->getAccountNumber() << "\n";
        cout << "  Active? : " << a->isActive() << "\n";
        cout << "  Balance: " << a->getBalance() << " EGP\n";
    }

    cout << "══════════════════════════════════════\n";
    cout << "Total accounts: " << accounts.size() << "\n\n";
}

void Bank::displayAllUsers() const
{

    if (users.empty())
    {
        cout << "No Users In The System.\n";
        return;
    }
    cout << "\n══════════════════════════════════════╗\n";
    cout << "         ALL BANK USERS            \n";
    cout << "══════════════════════════════════════╝\n\n";

    for (const auto &u : users)
    {
        cout << "  Owner: " << u->getName() << "\n";
        cout << "  ID: " << u->getPersonID() << ")\n";
        cout << "  User Namer: " << u->getUsername() << "\n";
        cout << "  Email: " << u->getEmail() << "\n";
        cout << "  Role: " << u->getRole() << "\n";
        cout << "  Password: " << u->getPassword() << "\n";
    }

    cout << "══════════════════════════════════════\n";
    cout << "Total Users: " << users.size() << "\n\n";
}

bool Bank::transferMoney(int fromAccount, int toAccount, double amount)
{
    auto from = findAccountByNumber(fromAccount);
    auto to = findAccountByNumber(toAccount);
    if (!from)
    {
        cout << "Source account not found!\n";
        return false;
    };
    if (!to)
    {
        cout << "Destination account not found!\n";
        return false;
    };
    if (amount <= 0)
    {
        cout << "Invalid amount!\n";
        return false;
    };
    if (from->getBalance() < amount)
    {
        cout << "Insufficient balance!\n";
        return false;
    }

    from->withdraw(amount);
    to->deposit(amount);
    cout << "Transfer of " << amount << " EGP completed.\n";
    return true;
}
