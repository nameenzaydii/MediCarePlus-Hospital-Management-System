
#ifndef NURSE_H
#define NURSE_H

#include "Staff.h"

class Nurse : public Staff
{
protected:
    string department;
    double shiftAllowance;
    int nightShifts;

public:

    // Parameterized Constructor
    Nurse(string i, string n, int a, string p,
          double salary, string dept,
          double allowance, int shifts);

    // Calculate Nurse Salary
    double calculateSalary() const override;

    // Display Nurse Information
    void display() const override;

    // Virtual Destructor
    virtual ~Nurse();
};

#endif
