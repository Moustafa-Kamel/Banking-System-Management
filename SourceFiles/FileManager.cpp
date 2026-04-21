#include "FileManager.h"
#include "User.h"
#include <fstream>
#include <iostream>
using namespace std;
 
void FileManager::saveAll(const Bank &bank, const string &filename)
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cout << "Unable to open file for saving!\n";
        return;
    }
 
    for (const auto &acc : bank.getAccounts())
    {
        auto owner = acc->getOwner();
        if (owner)
        {
            file << "Account|"
                 << owner->getName()        << "|"
                 << owner->getPersonID()    << "|"
                 << acc->getAccountNumber() << "|"
                 << acc->getBalance()       << "|"
                 << acc->getPIN()           << "|"
                 << (acc->isActive() ? "1" : "0") << "\n";
        }
    }
 
    for (const auto &usr : bank.getUsers())
    {
        file << "User|"
             << usr->getName()       << "|"
             << usr->getPersonID()   << "|"
             << usr->getUsername()   << "|"
             << usr->getEmail()      << "|"
             << usr->getRole()       << "|"
             << usr->getPassword()   << "\n";
    }
 
    file.close();
    cout << "Data saved to " << filename << "\n";
}
 
void FileManager::loadAll(Bank &bank, const string &filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "No saved data found. Starting fresh.\n";
        return;
    }
 
    string line;
    while (getline(file, line))
    {
        if (line.empty()) continue;
 
        // split by '|'
        vector<string> parts;
        string token;
        for (char c : line)
        {
            if (c == '|') { parts.push_back(token); token.clear(); }
            else token += c;
        }
        parts.push_back(token);
 
        if (parts[0] == "Account" && parts.size() == 7)
        {
            string name     = parts[1];
            string personID = parts[2];
            int    accNum   = stoi(parts[3]);
            double balance  = stod(parts[4]);
            string pin      = parts[5];
            bool   active   = parts[6] == "1";
 
            auto owner = make_shared<User>(name, personID, "temp", "temp@temp.com", "client", "temp");
            bank.createAccount(owner, accNum, balance, pin);
        }
        else if (parts[0] == "User" && parts.size() == 7)
        {
            bank.addUser(make_shared<User>(
                parts[1], parts[2], parts[3], parts[4], parts[5], parts[6]));
        }
    }
 
    file.close();
    cout << "Data loaded from " << filename << "\n";
}