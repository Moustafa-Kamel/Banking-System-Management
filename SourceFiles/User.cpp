#include "User.h"
#include <string>
#include "Person.h"
#include <iostream>
using namespace std;

User::User(const string &name, const string &personID, const string &userName, const string &email, const string &role, const string &password) : Person(name, personID), username(userName), email(email), role(role), password(password) {}

const string &User::getUsername() const
{
    return username;
}
const string &User::getEmail() const
{
    return email;
}

const string &User::getRole() const
{
    return role;
}
const string &User::getPassword() const
{
    return password;
}
void User::displayInfo() const
{
    cout << "\n══════════════════════════════════════╗\n";
    cout << " USER INFORMATION \n";
    cout << "══════════════════════════════════════╝\n";
    cout << " Owner: " << getName() << "\n";
    cout << " ID: " << getPersonID() << ")\n";
    cout << " Username : " << username << "\n";
    cout << " Email    : " << email << "\n";
    cout << " Role     : " << role << "\n";
    cout << "══════════════════════════════════════\n\n";
}