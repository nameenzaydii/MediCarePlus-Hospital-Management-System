
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>

#include "Patient.h"
#include "Bill.h"
#include "Exceptions.h"

using namespace std;

// Fixed-size record for binary bill storage
struct BillRecord
{
    int billId;
    char patientId[10];
    double netTotal;
};

class FileManager
{
public:

    // =====================================
    // SAVE ALL PATIENTS
    // =====================================
    static void savePatients(const vector<Patient*>& patients)
    {
        ofstream file("patients.txt");

        if (!file.is_open())
            throw FileAccessException();

        for (Patient* p : patients)
        {
            if (p == nullptr)
                continue;

            file << quoted(p->getId()) << " "
                 << quoted(p->getName()) << " "
                 << p->getAge() << " "
                 << quoted(p->getPhone()) << " "
                 << p->getHistoryCount();

            for (int i = 0; i < p->getHistoryCount(); i++)
            {
                file << " "
                     << quoted(p->getDiagnosis(i));
            }

            file << endl;
        }

        file.close();
    }

    // =====================================
    // LOAD ALL PATIENTS
    // =====================================
    static void loadPatients(vector<Patient*>& patients)
    {
        ifstream file("patients.txt");

        if (!file.is_open())
            throw FileAccessException();

        string id, name, phone, diagnosis;
        int age, historyCount;

        while (file >> quoted(id)
                    >> quoted(name)
                    >> age
                    >> quoted(phone)
                    >> historyCount)
        {
            Patient* p = new Patient(id, name, age, phone);

            for (int i = 0; i < historyCount; i++)
            {
                if (file >> quoted(diagnosis))
                {
                    p->addDiagnosis(diagnosis);
                }
            }

            patients.push_back(p);
        }

        file.close();
    }

    // =====================================
    // SAVE FINALISED BILLS IN BINARY FILE
    // =====================================
    static void saveBills(const vector<Bill*>& bills)
    {
        ofstream file("bills.dat", ios::binary | ios::app);

        if (!file.is_open())
            throw FileAccessException();

        for (Bill* bill : bills)
        {
            if (bill == nullptr || !bill->isFinalised())
                continue;

            BillRecord record{};

            record.billId = bill->getBillId();

            string id = bill->getPatientId();

            id.copy(record.patientId, 9);
            record.patientId[9] = '\0';

            record.netTotal = bill->getNetTotal();

            file.write(
                reinterpret_cast<const char*>(&record),
                sizeof(BillRecord)
            );
        }

        file.close();
    }

    // =====================================
    // READ Nth BILL RECORD DIRECTLY
    // =====================================
    static bool readBillRecord(int n, BillRecord& record)
    {
        ifstream file("bills.dat", ios::binary);

        if (!file.is_open())
            throw FileAccessException();

        file.seekg(0, ios::end);

        streampos fileSize = file.tellg();

        int totalRecords =
            static_cast<int>(fileSize / sizeof(BillRecord));

        if (n < 0 || n >= totalRecords)
        {
            file.close();
            return false;
        }

        file.seekg(
            static_cast<streamoff>(n) * sizeof(BillRecord),
            ios::beg
        );

        file.read(
            reinterpret_cast<char*>(&record),
            sizeof(BillRecord)
        );

        bool success = file.good();

        file.close();

        return success;
    }
};

#endif
