
#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"

class Patient : public Person
{
private:
    string* medicalHistory;
    int count;
    int capacity;

    static int nextPatientNumber;

    static string generatePatientId();

public:

    // Default Constructor
    Patient();

    // Parameterized Constructor
    Patient(string n, int a, string p, int cap = 2);

    // Copy Constructor
    Patient(const Patient& other);

    // Copy Assignment Operator
    Patient& operator=(const Patient& other);

    // Add Medical History
    void addDiagnosis(string diagnosis);
    
    // Medical History Getters
    int getHistoryCount() const;
    string getDiagnosis(int index) const;

    // Display Patient Information
    void display() const override;

    // Destructor
    ~Patient() override;

    // Constructor for loading patient from file
Patient(string savedId, string n, int a, string p);

// Update patient ID counter
static void updateNextPatientNumber(int number);
};

#endif
