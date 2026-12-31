

#include "Staff.h"
#include <iostream>
using namespace std;

// Parameterized Constructor
Staff::Staff(string i, string n, int a, string p, double salary)
    : Person(i, n, a, p)
{
    baseSalary = salary;
}

// Getter
double Staff::getBaseSalary() const
{
    return baseSalary;
}

// Destructor
Staff::~Staff()
{
    cout << "Staff Destructor Called" << endl;
}
