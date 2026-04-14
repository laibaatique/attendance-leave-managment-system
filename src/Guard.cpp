#include "Guard.h"           // Include the Guard class header
//#include "Employee.h"        // Include the Employee class header to interact with Employee objects
#include <iostream>          // Include iostream for input/output operations
#include <fstream>           // Include fstream for file handling

using namespace std;

// Initialize static count variable for generating unique Guard IDs
int Guard::count = 1;

// Constructor to initialize a Guard with auto-generated ID and provided name and CNIC
Guard::Guard(const std::string& name, const std::string& cnic) : AllWorkers(name, cnic), onDuty(false)
{
    id = count; // Set the unique ID for the Guard
    count++;    // Increment the count for the next Guard
    attendanceInterface = nullptr;
}

// Constructor to initialize a Guard with provided ID, name, CNIC, and onDuty status
Guard::Guard(int id, string name, string cnic, bool onDuty) : AllWorkers(name, cnic)
{
    this->id = id;       // Set the Guard's ID
    this->name = name;   // Set the Guard's name
    this->cnic = cnic;   // Set the Guard's CNIC
    this->onDuty = onDuty; // Set the Guard's duty status
    attendanceInterface = nullptr;
    count++;
}


// Getter for the Guard's ID
int Guard::getID() const
{
    return this->id; // Return the Guard's ID
}

bool Guard::markCheckInTime()
{
    int empID;
    cout << "\nEnter the employee ID : ";
    cin >> empID;
    return attendanceInterface->markCheckIn(empID, this->getID());
}

bool Guard::markCheckOutTime()
{
    int empID;
    cout << "\nEnter the employee ID : ";
    cin >> empID;
    return attendanceInterface->markCheckOut(empID);
}


void Guard::setOnDutyTrue(System* s)
{
    onDuty = true;
    attendanceInterface = s;
    // attendanceInterface = dynamic_cast<AttendanceInterface*>(s);
}
//// Marks the check-in time for an Employee (if the Guard is on duty)
//bool Guard::markCheckInTime(Employee* emp)
//{
//    if (!onDuty) // If the Guard is not on duty, return false
//        return false;
//
//    AttendanceData* attendanceDataOfEmployee = emp->getAttendnaceData();
//    if (!attendanceDataOfEmployee)
//        return false;
//
//    // Get the current date
//    time_t t = time(0);
//    struct tm nowP;
//    struct tm* now = &nowP;     // Pointer to the tm structure
//    localtime_s(now, &t);
//    string currentDate = to_string(now->tm_mday) + "/" + to_string(now->tm_mon + 1) + "/" + to_string(now->tm_year + 1900);
//
//    vector<Attendance*> attendanceRecords = attendanceDataOfEmployee->getAttendanceRecords();
//    if (!attendanceRecords.empty()) // Ensure there are attendance records
//    {
//        Attendance* lastRecord = attendanceRecords.back(); // Get the last attendance record
//        if (lastRecord->getDate() == currentDate) // Check if it's today's date
//        {
//            cerr << "Attendance for " << currentDate << " already exists for employee ID: " << emp->getID() << endl;
//            return false; // Attendance for the same day already exists
//        }
//    }
//
//    // Create a new Attendance object and set the Guard's ID for check-in
//    Attendance* newAttendance = new Attendance(this->id);
//
//    // Add the new attendance record to the Employee's attendance data
//    attendanceDataOfEmployee->addAttendance(newAttendance);
//
//    return true; // Return true to indicate successful check-in
//}

//// Marks the check-out time for an Employee (if the Guard is on duty)
//bool Guard::markCheckOutTime(Employee* emp)
//{
//    if (!onDuty) // If the Guard is not on duty, return false
//        return false;
//
//    // Get the Employee's attendance data and mark the checkout time
//    AttendanceData* attendanceDataOfEmployee = emp->getAttendnaceData();
//    attendanceDataOfEmployee->markCheckout();
//
//    return true; // Return true to indicate successful check-out
//}

// Getter to check if the Guard is on duty
bool Guard::isOnDuty() const
{
    return onDuty; // Return the Guard's on-duty status
}

// Setter to update the Guard's on-duty status
void Guard::setOnDutyFalse()
{
    onDuty = false; // Set the Guard's on-duty status
}

// Displays the Guard's details (ID, name, CNIC)
void Guard::displayGuardDetails()
{
    cout << "\n Guard ID :" << this->id << endl
        << "Name : " << name << endl
        << "CNIC : " << cnic; // Display the Guard's ID, name, and CNIC
}

// Saves the Guard's data to the "guards.txt" file
bool Guard::saveDataToFile()
{
    ofstream empFile("guards.txt", ios::out | ios::app); // Open the guards file for writing

    if (!empFile) // Check if the file was opened successfully
    {
        cerr << "Error: Could not open file Guard for writing." << endl;
        return 0; // Return false if file opening fails
    }

    // Write the Guard's data to the file (ID, name, CNIC, onDuty status)
    empFile << "#" << to_string(id) << "|" << name << '|' << cnic << "|" << to_string(onDuty) << "$" << endl;

    empFile.close(); // Close the file
    return 1;        // Return true on successful file write
}
