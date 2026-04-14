#include "AllWorkers.h" // Include the header file for the AllWorkers class
#include <iostream>      // Include the iostream library for input/output
using namespace std;

// Default constructor to initialize AllWorkers with default values
AllWorkers::AllWorkers() : name(""), cnic("") {}

// Parameterized constructor to initialize AllWorkers with provided values
AllWorkers::AllWorkers(const string& name, const string& cnic)
    :name(name), cnic(cnic) {}


// Getter method to retrieve the name of the worker
string AllWorkers::getName() const
{
    return name;
}

// Setter method to set a new name for the worker
void AllWorkers::setName(const string& newName)
{
    name = newName;
}

// Getter method to retrieve the CNIC of the worker
string AllWorkers::getCNIC() const
{
    return cnic;
}

// Setter method to set a new CNIC for the worker
void AllWorkers::setCNIC(const string& newCNIC)
{
    cnic = newCNIC;
}
