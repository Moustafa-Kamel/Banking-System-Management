#pragma once
using namespace std;
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "Account.h"
#include"User.h"
#include"Person.h"
class Bank
{
private:
    string bankName;
    vector<shared_ptr<User>> users;
    vector<shared_ptr<Account>> accounts;

public:
    Bank(const string &bankName);
    const vector<shared_ptr<Account>>& getAccounts()const; 
    const vector<shared_ptr<User>>& getUsers()const; 
     
    void addUser(shared_ptr<User> user);
    shared_ptr<User> findUserByID(const string &personID) const;
    
    bool createAccount(shared_ptr<Person> owner, int accountNumber, double initialBalance, const string &pin); 
    shared_ptr<Account> findAccountByNumber(int accountNumber) const;
    void displayAllAccounts() const;
    void displayAllUsers() const;
    bool transferMoney(int fromAccount, int toAccount, double amount);


};