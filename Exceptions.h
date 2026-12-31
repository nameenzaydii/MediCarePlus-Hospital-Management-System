
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// Base Exception Class
class HospitalException : public runtime_error
{
public:
    HospitalException(string message)
        : runtime_error(message)
    {
    }
};

// Invalid Age Exception
class InvalidAgeException : public HospitalException
{
public:
    InvalidAgeException()
        : HospitalException("Invalid patient age!")
    {
    }
};

// Doctor Unavailable Exception
class DoctorUnavailableException : public HospitalException
{
public:
    DoctorUnavailableException()
        : HospitalException("Doctor is not available!")
    {
    }
};

// Duplicate ID Exception
class DuplicateIDException : public HospitalException
{
public:
    DuplicateIDException()
        : HospitalException("Duplicate ID detected!")
    {
    }
};

// File Access Exception
class FileAccessException : public HospitalException
{
public:
    FileAccessException()
        : HospitalException("Unable to access file!")
    {
    }
};

#endif
