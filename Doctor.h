
#ifndef DOCTOR_H
#define DOCTOR_H

#include "Staff.h"
#include "Billable.h"

class Doctor : public Staff, public Billable
{
protected:
    string specialization;
    double consultationFee;
    int patientsTreated;

public:

    // Parameterized Constructor
    Doctor(string i, string n, int a, string p,
           double salary, string spec,
           double fee, int treated);

    // Calculate Salary
    virtual double calculateSalary() const override;

    // Calculate Consultation Charge
    double getCharge() const override;

    // Display Doctor Information
    void display() const override;

    // Virtual Destructor
    virtual ~Doctor();
};

#endif
