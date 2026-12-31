
#ifndef STAFF_H
#define STAFF_H

#include "Person.h"

// Staff is an abstract class
// Public inheritance: Staff IS-A Person

class Staff : public Person
{
protected:
    double baseSalary;

public:

    // Parameterized Constructor
    Staff(string i, string n, int a, string p, double salary);

    // Pure Virtual Function
    virtual double calculateSalary() const = 0;

    // Getter
    double getBaseSalary() const;

    // Virtual Destructor
    virtual ~Staff();
};

#endif
