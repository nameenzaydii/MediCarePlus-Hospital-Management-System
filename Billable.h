
#ifndef BILLABLE_H
#define BILLABLE_H

#include <string>
using namespace std;

// Abstract Interface
class Billable
{
public:

    // Pure Virtual Function
    virtual double getCharge() const = 0;

    // Virtual Destructor
    virtual ~Billable() {}
};

#endif
