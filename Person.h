
#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

class Person
{
protected:
    string id;
    string name;
    int age;
    string phone;

public:

    // Parameterized Constructor
    Person(string i, string n, int a, string p);

    // Pure Virtual Function
    virtual void display() const = 0;

    // Getters
    string getId() const;
    string getName() const;
    int getAge() const;
    string getPhone() const;

    // Setters
    Person& setName(string n);
    Person& setPhone(string p);

    // Virtual Destructor
    virtual ~Person();
};

#endif
