using namespace std;
#include <string>
#include "Person.h"

Person::Person(const string& name, const string& personID) : name(name),personID(personID)
{} 

const string& Person::getName() const
{
    return name;
}

const string& Person::getPersonID() const
{
    return personID;
}
