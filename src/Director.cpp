#include "Director.h"              // Include the Director class header
#include "Notify.h"                // Include Notify class for sending notifications
#include <iostream>                // Include iostream for input/output operations
#include <fstream>                 // Include fstream for file handling
#include"DirectorApprovalProcessing.h"
using namespace std;

// Default constructor for Director
Director::Director() : AllWorkers()
{
    id = 1;                        // Set default ID
    report = nullptr;              // Initialize report interface pointer to nullptr
    role = nullptr;
}

// Parameterized constructor for Director
Director::Director(int id, const string& name, const string& cnic, ReportInterface* report, ApprovalRoleInterface* role)
    : AllWorkers(name, cnic)
{
    this->id = id;                        // Set director ID
    this->name = name;                    // Set director name
    this->cnic = cnic;                    // Set director CNIC
    this->report = report;   // Assign report interface
    this->role = role;

}

// Destructor for Director
Director::~Director()
{

    report = nullptr;          // Reset report interface pointer
    role = nullptr;
}

// Method to view and process pending leave applications
void Director::viewPendingLeaves()
{
    DirectorApprovalProcessing* process = new DirectorApprovalProcessing();
    role->approveLeave(process, 0);
}
//{

// Retrieves the ID of the Director
int Director::getID() const
{
    return this->id; // Return the Director's ID
}


// Displays the details of the Director in a formatted manner
void Director::displayDirectorDetails()
{
    // Print the Director's ID, name, and CNIC to the console
    cout << "\nDirector ID :" << this->id << endl
        << "Name : " << name << endl
        << "CNIC : " << cnic;
}

// Saves the Director's details to a file
bool Director::saveDataToFile()
{
    // Open the file "director.txt" in write mode, truncating any existing content
    ofstream empFile("director.txt", ios::out | ios::trunc);

    // Check if the file was successfully opened
    if (!empFile)
    {
        cerr << "Error: Could not open file Director for writing." << endl; // Print an error message
        return 0; // Return false to indicate failure
    }

    // Write the Director's details to the file in a formatted manner
    empFile << "#" << to_string(id) << "|" << name << '|' << cnic << "$" << endl;

    // Close the file
    empFile.close();
    return 1; // Return true to indicate success
}
