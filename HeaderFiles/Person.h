#pragma once
using namespace std;
#include <string>
class Person
{
private:
    string name;
    string personID;
    virtual void displayInfo() const = 0;

public:
    Person(const string &name, const string &personID);
    const string& getName() const;
    const string& getPersonID() const;
    virtual ~Person() = default;
};