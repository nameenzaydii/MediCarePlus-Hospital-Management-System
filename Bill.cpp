
#include "Bill.h"
#include <stdexcept>
#include <iomanip>
using namespace std;

// Initialize Static Variables
int Bill::nextBillId = 1;
double Bill::totalRevenue = 0;

// Constructor
Bill::Bill(string id, int age)
{
    if (age < 0 || age > 120)
        throw invalid_argument("Invalid patient age!");

    billId = nextBillId++;
    patientId = id;
    patientAge = age;
    finalised = false;
}

// Function Overloading 1
void Bill::addCharge(double amount)
{
    addCharge("General Charge", amount);
}

// Function Overloading 2
void Bill::addCharge(string description, double amount)
{
    if (finalised)
        throw runtime_error("Cannot modify a finalised bill!");

    if (amount < 0)
        throw invalid_argument("Charge cannot be negative!");

    charges.push_back({description, amount});
}

// Calculate Subtotal
double Bill::getSubtotal() const
{
    double total = 0;

    for (const ChargeItem& item : charges)
    {
        total += item.amount;
    }

    return total;
}

// Calculate Discount (R9)
double Bill::getDiscount() const
{
    if (patientAge >= 60)
        return getSubtotal() * 0.15;

    return 0;
}

// Calculate Net Total
double Bill::getNetTotal() const
{
    return getSubtotal() - getDiscount();
}

// Finalise Bill
void Bill::finaliseBill()
{
    if (finalised)
        throw runtime_error("Bill already finalised!");

    totalRevenue += getNetTotal();
    finalised = true;
}

// Getters
int Bill::getBillId() const
{
    return billId;
}

string Bill::getPatientId() const
{
    return patientId;
}

// Static Revenue
double Bill::getTotalRevenue()
{
    return totalRevenue;
}

// Operator + (R10)
Bill Bill::operator+(const Bill& other) const
{
  if (patientId != other.patientId ||
    patientAge != other.patientAge)
{
    throw runtime_error(
        "Cannot combine bills of different patients!"
    );
}
    Bill combined(patientId, patientAge);

    combined.charges = charges;

    for (const ChargeItem& item : other.charges)
    {
        combined.charges.push_back(item);
    }

    return combined;
}

// Operator >
bool Bill::operator>(const Bill& other) const
{
    return getNetTotal() > other.getNetTotal();
}

// Friend Function <<
ostream& operator<<(ostream& out, const Bill& bill)
{
    out << "\n========== HOSPITAL BILL ==========\n";

    out << "Bill ID: " << bill.billId << endl;
    out << "Patient ID: " << bill.patientId << endl;
    out << "Patient Age: " << bill.patientAge << endl;

    out << "\n--- Charge Details ---\n";

    for (const Bill::ChargeItem& item : bill.charges)
    {
        out << item.description
            << ": PKR " << item.amount << endl;
    }

    out << "-----------------------------------\n";

    out << "Subtotal: PKR " << bill.getSubtotal() << endl;
    out << "Discount: PKR " << bill.getDiscount() << endl;
    out << "Net Total: PKR " << bill.getNetTotal() << endl;

    out << "===================================\n";

    return out;
}
// Check if Bill is Finalised
bool Bill::isFinalised() const
{
    return finalised;
}