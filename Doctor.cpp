
#include "Doctor.h"
#include <iostream>
using namespace std;

// Doctor Constructor
Doctor::Doctor(string i, string n, int a, string p,
               double salary, string spec,
               double fee, int treated)
    : Staff(i, n, a, p, salary)
{
    specialization = spec;
    consultationFee = fee;
    patientsTreated = treated;

    cout << "Doctor Constructor Called" << endl;
}

// Calculate Doctor Salary (R6)
double Doctor::calculateSalary() const
{
    return baseSalary +
           (consultationFee * patientsTreated * 0.30);
}

// Get Consultation Charge
double Doctor::getCharge() const
{
    return consultationFee;
}

// Display Doctor Information
void Doctor::display() const
{
    cout << "\n--- Doctor Information ---" << endl;
    cout << "Doctor ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Phone: " << phone << endl;
    cout << "Specialization: " << specialization << endl;
    cout << "Base Salary: " << baseSalary << endl;
    cout << "Consultation Fee: " << consultationFee << endl;
    cout << "Patients Treated: " << patientsTreated << endl;
    cout << "Total Salary: " << calculateSalary() << endl;
}

// Destructor
Doctor::~Doctor()
{
    cout << "Doctor Destructor Called" << endl;
}
