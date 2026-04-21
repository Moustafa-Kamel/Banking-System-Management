#include <iostream>
#include <string>
#include <memory>
#include "Bank.h"
#include "User.h"
#include "FileManager.h"

using namespace std;
 
int main()
{
    cout << "======================================\n";
    cout << "    Welcome to Guba Banking System    \n";
    cout << "======================================\n\n";
 
    Bank bank("Guba National Bank");
    string filename = "bank_data.txt";
 
    // Load existing data
    FileManager::loadAll(bank, filename);
 
    auto user1 = make_shared<User>("Moustafa", "7", "mostafa_k", "m@email.com", "owner", "1234");
    auto user2 = make_shared<User>("Abdo", "10", "Abdo_A", "a@email.com", "customer", "5678");
 
    bank.addUser(user1);
    bank.addUser(user2);
 
    bank.createAccount(user1, 1001, 500.0, "1111");
    bank.createAccount(user2, 1002, 100.0, "2222");
 
    bank.displayAllAccounts();
    bank.displayAllUsers();
 
    cout << "\n--- Moustafa deposits 200 EGP ---\n";
    auto acc1 = bank.findAccountByNumber(1001);
    if (acc1) acc1->deposit(200.0);
 
    cout << "\n--- Abdo tries to withdraw 300 EGP ---\n";
    auto acc2 = bank.findAccountByNumber(1002);
    if (acc2) acc2->withdraw(300.0);
 
    cout << "\n--- Transfer 100 EGP from Moustafa to Abdo ---\n";
    bank.transferMoney(1001, 1002, 100.0);
 
    cout << "\n=== TRANSACTION HISTORY ===\n";
    if (acc1) { cout << "\nMoustafa:\n"; acc1->displayHistory(); }
    if (acc2) { cout << "\nAbdo:\n";     acc2->displayHistory(); }
 
    cout << "\n--- Final Status ---\n";
    bank.displayAllAccounts();
 
    FileManager::saveAll(bank, filename);
    cout << "\nDone!\n";
    return 0;
}