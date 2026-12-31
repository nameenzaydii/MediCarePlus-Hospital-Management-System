
#ifndef SURGEON_H
#define SURGEON_H

#include "Doctor.h"

// Surgeon inherits from Doctor
class Surgeon : public Doctor
{
private:
    double surgeryBonus;
    int surgeriesPerformed;

public:

    // Parameterized Constructor
    Surgeon(string i, string n, int a, string p,
            double salary, string spec,
            double fee, int treated,
            double bonus, int surgeries);

    // Calculate Surgeon Salary (R7)
    double calculateSalary() const override;

    // Display Surgeon Information
    void display() const override;

    // Getter
    int getSurgeriesPerformed() const;

    // Destructor
    ~Surgeon();
};

#endif
