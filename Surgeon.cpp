
#include "Surgeon.h"
#include <iostream>
using namespace std;

// Surgeon Constructor
Surgeon::Surgeon(string i, string n, int a, string p,
                 double salary, string spec,
                 double fee, int treated,
                 double bonus, int surgeries)
    : Doctor(i, n, a, p, salary, spec, fee, treated)
{
    surgeryBonus = bonus;
    surgeriesPerformed = surgeries;

    cout << "Surgeon Constructor Called" << endl;
}

// Calculate Surgeon Salary (R7)
double Surgeon::calculateSalary() const
{
    return Doctor::calculateSalary() +
           (surgeryBonus * surgeriesPerformed);
}

// Getter
int Surgeon::getSurgeriesPerformed() const
{
    return surgeriesPerformed;
}

// Display Surgeon Information
void Surgeon::display() const
{
    Doctor::display();

    cout << "Surgery Bonus: " << surgeryBonus << endl;
    cout << "Surgeries Performed: " << surgeriesPerformed << endl;
    cout << "Final Surgeon Salary: " << calculateSalary() << endl;
}

// Destructor
Surgeon::~Surgeon()
{
    cout << "Surgeon Destructor Called" << endl;
}
