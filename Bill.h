
#ifndef BILL_H
#define BILL_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Bill
{
private:

    struct ChargeItem
    {
        string description;
        double amount;
    };

    int billId;
    string patientId;
    int patientAge;

    vector<ChargeItem> charges;

    bool finalised;

    static int nextBillId;
    static double totalRevenue;

public:

    // Constructor
    Bill(string id, int age);

    // Function Overloading
    void addCharge(double amount);
    void addCharge(string description, double amount);

    // Calculate Subtotal
    double getSubtotal() const;

    // Calculate Discount
    double getDiscount() const;

    // Calculate Net Total
    double getNetTotal() const;

    // Finalise Bill
    void finaliseBill();

    // Getters
    int getBillId() const;
    string getPatientId() const;
    bool isFinalised() const;

    // Static Revenue
    static double getTotalRevenue();

    // Operator Overloading
    Bill operator+(const Bill& other) const;

    bool operator>(const Bill& other) const;

    // Friend Function
    friend ostream& operator<<(ostream& out, const Bill& bill);
};

#endif
