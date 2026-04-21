#pragma once
using namespace std;
#include <string>
#include "Person.h"
#include<memory>
class User : public Person
{
private:
    string username;
    string email;
    string role;
    string password;

public:
    User(const string& name, const string& personID, const string &userName, const string &email, const string &role, const string &password);
    const string &getUsername() const;
    const string &getEmail() const;
    const string &getRole() const;
    const string &getPassword() const;
    void displayInfo() const override;
};
