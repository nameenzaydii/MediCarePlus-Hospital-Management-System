
#include "Patient.h"
#include <iostream>
#include <sstream>
#include <iomanip>
using namespace std;

// Initialize static variable
int Patient::nextPatientNumber = 1;

// Generate Automatic Patient ID
string Patient::generatePatientId()
{
    stringstream ss;

    ss << "P-" << setw(3) << setfill('0')
       << nextPatientNumber++;

    return ss.str();
}

// Default Constructor
Patient::Patient()
    : Person(generatePatientId(), "Unknown", 0, "Not Provided")
{
    capacity = 2;
    count = 0;
    medicalHistory = new string[capacity];

    cout << "Default Patient Constructor Called" << endl;
}

// Parameterized Constructor
Patient::Patient(string n, int a, string p, int cap)
    : Person(generatePatientId(), n, a, p)
{
    capacity = (cap > 0) ? cap : 2;
    count = 0;

    medicalHistory = new string[capacity];

    cout << "Parameterized Patient Constructor Called" << endl;
}
// Constructor for loading patient from file
Patient::Patient(string savedId, string n, int a, string p)
    : Person(savedId, n, a, p)
{
    capacity = 2;
    count = 0;
    medicalHistory = new string[capacity];

    // Update ID counter from saved patient ID
    if (savedId.length() > 2 && savedId.substr(0, 2) == "P-")
    {
        int number = stoi(savedId.substr(2));
        updateNextPatientNumber(number);
    }

    cout << "Patient Loaded from File" << endl;
}

// Update patient ID counter
void Patient::updateNextPatientNumber(int number)
{
    if (number >= nextPatientNumber)
    {
        nextPatientNumber = number + 1;
    }
}
// Copy Constructor (Deep Copy)
Patient::Patient(const Patient& other)
    : Person(generatePatientId(),
             other.name,
             other.age,
             other.phone)
{
    capacity = other.capacity;
    count = other.count;

    medicalHistory = new string[capacity];

    for (int i = 0; i < count; i++)
    {
        medicalHistory[i] = other.medicalHistory[i];
    }

    cout << "Patient Copy Constructor Called" << endl;
}

// Copy Assignment Operator
Patient& Patient::operator=(const Patient& other)
{
    if (this != &other)
    {
        string* newHistory = new string[other.capacity];

        for (int i = 0; i < other.count; i++)
        {
            newHistory[i] = other.medicalHistory[i];
        }

        delete[] medicalHistory;

        medicalHistory = newHistory;
        capacity = other.capacity;
        count = other.count;

        name = other.name;
        age = other.age;
        phone = other.phone;
    }

    return *this;
}

// Add Medical Diagnosis
void Patient::addDiagnosis(string diagnosis)
{
    if (count == capacity)
    {
        int newCapacity = capacity * 2;

        string* newHistory = new string[newCapacity];

        for (int i = 0; i < count; i++)
        {
            newHistory[i] = medicalHistory[i];
        }

        delete[] medicalHistory;

        medicalHistory = newHistory;
        capacity = newCapacity;
    }

    medicalHistory[count] = diagnosis;
    count++;
}

// Display Patient Details
void Patient::display() const
{
    cout << "\n--- Patient Information ---" << endl;

    cout << "Patient ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Phone: " << phone << endl;

    cout << "Medical History:" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << i + 1 << ". "
             << medicalHistory[i] << endl;
    }
}

// Destructor
Patient::~Patient()
{
    delete[] medicalHistory;

    cout << "Patient Destructor Called" << endl;
}
// Get Medical History Count
int Patient::getHistoryCount() const
{
    return count;
}

// Get Diagnosis by Index
string Patient::getDiagnosis(int index) const
{
    if (index >= 0 && index < count)
    {
        return medicalHistory[index];
    }

    return "";
}