
#include "Nurse.h"
#include <iostream>
using namespace std;

// Nurse Constructor
Nurse::Nurse(string i, string n, int a, string p,
             double salary, string dept,
             double allowance, int shifts)
    : Staff(i, n, a, p, salary)
{
    department = dept;
    shiftAllowance = allowance;
    nightShifts = shifts;

    cout << "Nurse Constructor Called" << endl;
}

// Calculate Nurse Salary (R5)
double Nurse::calculateSalary() const
{
    return baseSalary + (shiftAllowance * nightShifts);
}

// Display Nurse Information
void Nurse::display() const
{
    cout << "\n--- Nurse Information ---" << endl;
    cout << "Nurse ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Phone: " << phone << endl;
    cout << "Department: " << department << endl;
    cout << "Base Salary: " << baseSalary << endl;
    cout << "Shift Allowance: " << shiftAllowance << endl;
    cout << "Night Shifts: " << nightShifts << endl;
    cout << "Total Salary: " << calculateSalary() << endl;
}

// Destructor
Nurse::~Nurse()
{
    cout << "Nurse Destructor Called" << endl;
}
