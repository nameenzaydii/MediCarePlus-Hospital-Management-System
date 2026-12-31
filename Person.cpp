
#include "Person.h"

// Constructor
Person::Person(string i, string n, int a, string p)
{
    id = i;
    name = n;
    age = a;
    phone = p;
}

// Get ID
string Person::getId() const
{
    return id;
}

// Get Name
string Person::getName() const
{
    return name;
}

// Get Age
int Person::getAge() const
{
    return age;
}
string Person::getPhone() const
{
    return phone;
}

// Set Name
Person& Person::setName(string n)
{
    name = n;
    return *this;
}

// Set Phone
Person& Person::setPhone(string p)
{
    phone = p;
    return *this;
}

// Destructor
Person::~Person()
{
    cout << "Person Destructor Called" << endl;
}


