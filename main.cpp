


#include <iostream>
#include <iomanip>
#include <vector>
#include <exception>

#include "Patient.h"
#include "Staff.h"
#include "Doctor.h"
#include "Nurse.h"
#include "Surgeon.h"
#include "Bill.h"
#include "Repository.h"
#include "Exceptions.h"
#include "FileManager.h"

using namespace std;

int main()
{
    cout << "===== MediCarePlus Hospital System =====" << endl;

    cout << fixed << setprecision(0);

    // =====================================
    // PART 1: PATIENT FILE LOADING
    // =====================================

    cout << "\n===== PATIENT FILE HANDLING =====" << endl;

    vector<Patient*> loadedPatients;

    try
    {
        FileManager::loadPatients(loadedPatients);

        cout << "Patients loaded successfully!" << endl;
        cout << "Total Loaded Patients: "
             << loadedPatients.size() << endl;

        for (Patient* p : loadedPatients)
        {
            p->display();
        }
    }
    catch (const FileAccessException& e)
    {
        cout << "Patient file not found or unavailable." << endl;
        cout << "Continuing with empty patient data." << endl;
    }

    // =====================================
    // PART 2: PATIENT TESTING
    // =====================================

    cout << "\n===== PATIENT TESTING =====" << endl;

    Patient p1;
    p1.display();

    Patient p2("Ali", 25, "03001234567");

    p2.addDiagnosis("Fever");
    p2.addDiagnosis("Headache");

    p2.display();

    Patient p3 = p2;
    p3.display();

    Patient p4;
    p4 = p2;
    p4.display();

    p2.addDiagnosis("Flu");
    p2.addDiagnosis("Cough");
    p2.addDiagnosis("Weakness");

    p2.display();

    // =====================================
    // PATIENT REPOSITORY
    // =====================================

    cout << "\n===== PATIENT REPOSITORY =====" << endl;

    Repository<Patient> patientRepo;

    patientRepo.add(&p1);
    patientRepo.add(&p2);
    patientRepo.add(&p3);
    patientRepo.add(&p4);

    cout << "\n--- Testing Duplicate ID ---" << endl;
    patientRepo.add(&p2);

    cout << "\n--- Finding Patient ---" << endl;

    Patient* foundPatient = patientRepo.find(p2.getId());

    if (foundPatient != nullptr)
        foundPatient->display();
    else
        cout << "Patient not found." << endl;

    cout << "\n--- All Patients ---" << endl;
    patientRepo.display();

    cout << "\n--- Removing Patient ---" << endl;
    patientRepo.remove(p1.getId());

    patientRepo.display();

    // =====================================
    // SAVE PATIENT DATA
    // =====================================

    vector<Patient*> allPatients = loadedPatients;

    allPatients.push_back(&p1);
    allPatients.push_back(&p2);
    allPatients.push_back(&p3);
    allPatients.push_back(&p4);

    try
    {
        FileManager::savePatients(allPatients);

        cout << "\nPatient data saved successfully in patients.txt"
             << endl;
    }
    catch (const FileAccessException& e)
    {
        cout << "Patient saving error: " << e.what() << endl;
    }

    // =====================================
    // PART 3: PAYROLL SYSTEM
    // =====================================

    cout << "\n===== HOSPITAL PAYROLL SYSTEM =====" << endl;

    vector<Staff*> staffList;

    staffList.push_back(new Doctor(
        "D-101", "Dr. Imran Qureshi", 45,
        "03001111111", 250000,
        "Cardiology", 3000, 40
    ));

    staffList.push_back(new Doctor(
        "D-102", "Dr. Farah Siddiqui", 42,
        "03002222222", 280000,
        "Neurology", 3500, 25
    ));

    staffList.push_back(new Surgeon(
        "D-103", "Dr. Haris Mirza", 50,
        "03003333333", 400000,
        "Cardiology", 5000, 20,
        40000, 6
    ));

    staffList.push_back(new Nurse(
        "N-201", "Nida Raza", 32,
        "03004444444", 90000,
        "Emergency", 2500, 8
    ));

    staffList.push_back(new Nurse(
        "N-202", "Kamran Ali", 35,
        "03005555555", 85000,
        "Emergency", 2500, 12
    ));

    // =====================================
    // DOCTOR REPOSITORY
    // =====================================

    cout << "\n===== DOCTOR REPOSITORY =====" << endl;

    Repository<Doctor> doctorRepo;

    for (Staff* s : staffList)
    {
        Doctor* d = dynamic_cast<Doctor*>(s);

        if (d != nullptr)
            doctorRepo.add(d);
    }

    Doctor* foundDoctor = doctorRepo.find("D-101");

    if (foundDoctor != nullptr)
        foundDoctor->display();

    cout << "\n--- All Doctors ---" << endl;
    doctorRepo.display();

    cout << "\n--- Removing Doctor ---" << endl;
    doctorRepo.remove("D-102");

    doctorRepo.display();

    // =====================================
    // SALARY CALCULATION
    // =====================================

    double totalPayroll = 0;

    cout << "\n--- Staff Salary Details ---" << endl;

    for (Staff* s : staffList)
    {
        double salary = s->calculateSalary();

        cout << "Staff ID: " << s->getId() << endl;
        cout << "Name: " << s->getName() << endl;
        cout << "Salary: PKR " << salary << endl;

        totalPayroll += salary;

        Surgeon* surgeon = dynamic_cast<Surgeon*>(s);

        if (surgeon != nullptr)
        {
            cout << "Type: Surgeon" << endl;

            cout << "Surgeries Performed: "
                 << surgeon->getSurgeriesPerformed() << endl;
        }

        cout << "------------------------" << endl;
    }

    cout << "\nTotal Hospital Payroll: PKR "
         << totalPayroll << endl;

    // =====================================
    // PART 4: BILLING SYSTEM
    // =====================================

    cout << "\n===== HOSPITAL BILLING SYSTEM =====" << endl;

    vector<Bill*> bills;

    try
    {
        Bill b1("P-001", 65);
        Bill b2("P-001", 65);

        b1.addCharge(5000);
        b1.addCharge("Medicine", 3000);
        b1.addCharge("Laboratory Test", 2000);

        b2.addCharge("X-Ray", 4000);
        b2.addCharge("Consultation", 1500);

        cout << "\nFirst Bill:" << endl;
        cout << b1;

        cout << "\nSecond Bill:" << endl;
        cout << b2;

        Bill combinedBill = b1 + b2;

        cout << "\nCombined Bill:" << endl;
        cout << combinedBill;

        cout << "\n--- Bill Comparison ---" << endl;

        if (b1 > b2)
            cout << "First bill is greater." << endl;
        else
            cout << "Second bill is greater or equal." << endl;

        // Finalise original bills
        b1.finaliseBill();
        b2.finaliseBill();

        cout << "\nTotal Hospital Revenue: PKR "
             << Bill::getTotalRevenue() << endl;

        bills.push_back(&b1);
        bills.push_back(&b2);

        // =====================================
        // SAVE FINALISED BILLS
        // =====================================

        FileManager::saveBills(bills);

        cout << "\nFinalised bills saved in bills.dat"
             << endl;

        // =====================================
        // READ Nth BILL RECORD
        // =====================================

        cout << "\n===== BINARY FILE READING =====" << endl;

        BillRecord record;

        if (FileManager::readBillRecord(0, record))
        {
            cout << "Bill Record Found!" << endl;

            cout << "Bill ID: "
                 << record.billId << endl;

            cout << "Patient ID: "
                 << record.patientId << endl;

            cout << "Net Total: PKR "
                 << record.netTotal << endl;
        }
        else
        {
            cout << "Bill record not found." << endl;
        }
    }
    catch (const FileAccessException& e)
    {
        cout << "File Error: " << e.what() << endl;
    }
    catch (const exception& e)
    {
        cout << "Billing Error: " << e.what() << endl;
    }

    // =====================================
    // PART 5: EXCEPTION HANDLING
    // =====================================

    cout << "\n===== EXCEPTION HANDLING =====" << endl;

    try
    {
        throw InvalidAgeException();
    }
    catch (const InvalidAgeException& e)
    {
        cout << "Invalid Age Error: " << e.what() << endl;
    }

    try
    {
        throw DoctorUnavailableException();
    }
    catch (const DoctorUnavailableException& e)
    {
        cout << "Doctor Error: " << e.what() << endl;
    }

    try
    {
        throw DuplicateIDException();
    }
    catch (const DuplicateIDException& e)
    {
        cout << "Duplicate ID Error: " << e.what() << endl;
    }

    // =====================================
    // PART 6: MEMORY CLEANUP
    // =====================================

    for (Staff* s : staffList)
    {
        delete s;
    }

    staffList.clear();

    for (Patient* p : loadedPatients)
    {
        delete p;
    }

    loadedPatients.clear();

    cout << "\n===== Program Finished =====" << endl;

    return 0;
}
