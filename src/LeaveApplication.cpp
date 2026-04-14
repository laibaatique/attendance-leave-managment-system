#include "LeaveApplication.h" // Include the LeaveApplication header
#include "Leave.h"            // Include the Leave class header for leave-related operations
#include <random>             // Include random for generating random numbers (if needed)
#include <iostream>           // Include iostream for input/output operations
#include <string>             // Include string for string manipulations
#include <fstream>            // Include fstream for file handling
using namespace std;

// Initialize the static count variable to 1 (used for assigning unique application IDs)
int LeaveApplication::count = 1;

// Utility function to convert a date string in "DD/MM/YYYY" format into a time_t object
time_t createTime(const string& dateStr)
{
    tm date = {}; // Initialize a tm structure to zero
    stringstream ss(dateStr); // Create a stringstream to parse the date string
    string token;

    // Parse day, month, and year from the string
    getline(ss, token, '/');
    date.tm_mday = stoi(token); // Day
    getline(ss, token, '/');
    date.tm_mon = stoi(token) - 1; // Month (zero-based)
    getline(ss, token);
    date.tm_year = stoi(token) - 1900; // Year (relative to 1900)

    return mktime(&date); // Convert tm structure to time_t
}

// Constructor to initialize a LeaveApplication with detailed attributes
LeaveApplication::LeaveApplication(int id, string app_date, string approval_date, string status, string type, string address, string reason, string leaveStart, string leaveEnd, string comments, bool approvalByDirector, Employee* emp)
{
    applicationID = id;            // Set application ID
    applicationDate = app_date;    // Set application date
    approvalDate = approval_date;  // Set approval date
    this->status = status;         // Set status
    this->type = type;             // Set leave type
    this->address = address;       // Set address for leave
    this->reason = reason;         // Set reason for leave
    this->leaveStart = leaveStart; // Set leave start date
    this->leaveEnd = leaveEnd;     // Set leave end date
    this->comments = comments;     // Set comments
    this->approvalByDirector = approvalByDirector; // Set director approval status
    this->emp = emp;               // Associate the application with an employee
    count++;
    // Convert the start and end dates from string to time_t
    time_t start = createTime(leaveStart);
    time_t end = createTime(leaveEnd);

    struct tm now1;
    // Convert start date to string (thread-safe)
    if (localtime_s(&now1, &start) != 0)
    {
        cerr << "Failed to get start date.\n";
        leaveStart = "";
    }
    else
    {
        leaveStart = to_string(now1.tm_mday) + "/" + to_string(now1.tm_mon + 1) + "/" + to_string(now1.tm_year + 1900);
    }

    struct tm now2;
    // Convert end date to string (thread-safe)
    if (localtime_s(&now2, &end) != 0)
    {
        cerr << "Failed to get end date.\n";
        leaveEnd = "";
    }
    else
    {
        leaveEnd = to_string(now2.tm_mday) + "/" + to_string(now2.tm_mon + 1) + "/" + to_string(now2.tm_year + 1900);
    }

    // Calculate the number of days between start and end dates
    double secondsDiff = difftime(end, start);
    int daysDiff = static_cast<int>(secondsDiff / (24 * 3600)) + 1;

    // Determine the type of leave and create the appropriate Leave object
    if (type == "casual" || type == "Casual")
    {
        leave = new CasualLeave(daysDiff, this);
    }
    else if (type == "earned" || type == "Earned")
    {
        leave = new EarnedLeave(daysDiff, this);
    }
    else if (type == "official" || type == "Official")
    {
        leave = new OfficialLeave(daysDiff, reason, this);
    }
    else
    {
        leave = new UnpaidLeave(daysDiff, reason, this);
    }

    // // Link the leave object to this application
     //leave->setLeaveApplication(this);
}

// Constructor to initialize LeaveApplication with partial details
LeaveApplication::LeaveApplication(const string& type, const string& reason, time_t start, time_t end, const string& address, Employee* emp)
    : type(type), reason(reason), address(address)
{
    approvalByDirector = 0; // Default: approval not required by director
    if (!emp->getSupervisor())
    {
        approvalByDirector = 1; // Approval required if no supervisor exists
    }
    comments = ""; // Initialize comments as empty
    applicationID = count++; // Assign a unique ID to the application
    this->emp = emp;         // Associate the application with an employee

    // Convert start and end dates to string
    struct tm now1;
    if (localtime_s(&now1, &start) != 0)
    {
        cerr << "Failed to get start date.\n";
        leaveStart = "";
    }
    else
    {
        leaveStart = to_string(now1.tm_mday) + "/" + to_string(now1.tm_mon + 1) + "/" + to_string(now1.tm_year + 1900);
    }

    struct tm now2;
    if (localtime_s(&now2, &end) != 0)
    {
        cerr << "Failed to get end date.\n";
        leaveEnd = "";
    }
    else
    {
        leaveEnd = to_string(now2.tm_mday) + "/" + to_string(now2.tm_mon + 1) + "/" + to_string(now2.tm_year + 1900);
    }

    // Set current date as application date
    time_t t = time(0);
    struct tm now;
    if (localtime_s(&now, &t) != 0)
    {
        cerr << "Failed to get current date.\n";
        applicationDate = "";
    }
    else
    {
        applicationDate = to_string(now.tm_mday) + "/" + to_string(now.tm_mon + 1) + "/" + to_string(now.tm_year + 1900);
    }

    status = "Pending"; // Default status is "Pending"

    // Calculate the number of leave days
    double secondsDiff = difftime(end, start);
    int daysDiff = static_cast<int>(secondsDiff / (24 * 3600)) + 1;

    // Create the appropriate Leave object based on leave type
    if (type == "casual" || type == "Casual")
    {
        leave = new CasualLeave(daysDiff, this);
    }
    else if (type == "earned" || type == "Earned")
    {
        leave = new EarnedLeave(daysDiff, this);
    }
    else if (type == "official" || type == "Official")
    {
        leave = new OfficialLeave(daysDiff, reason, this);
    }
    else
    {
        leave = new UnpaidLeave(daysDiff, reason, this);
    }

    // Link the leave object to this application
  //  leave->setLeaveApplication(this);
}
// Returns the Employee object associated with this LeaveApplication
Employee* LeaveApplication::getEmployee()
{
    return emp; // Return the pointer to the associated employee
}

// Sets whether the leave is approved by the director
void LeaveApplication::setApprovalByDirector(bool b1)
{
    approvalByDirector = b1; // Update the approvalByDirector status
}

// Retrieves the employee ID of the associated employee
int LeaveApplication::getEmployeeID()
{
    return emp->getID(); // Return the ID of the associated employee
}

// Returns the Leave object associated with this LeaveApplication
Leave* LeaveApplication::getLeave()
{
    return leave; // Return the pointer to the associated leave object
}

// Checks if the leave is approved by the director
bool LeaveApplication::getApprovalByDirector()
{
    return approvalByDirector; // Return the approval status
}

// Sets a new Leave object for this LeaveApplication
void LeaveApplication::setLeave(Leave* l1)
{
    leave = l1; // Update the leave pointer to the new Leave object
}

// Retrieves the reason for the leave application
string LeaveApplication::getReason()
{
    return reason; // Return the reason as a string
}

// Displays the details of the leave application to the console
void LeaveApplication::displayApplicationDetails()
{
    cout << "\nApplication ID : " << this->applicationID << endl;
    cout << this->getStartDate() << " to " << this->getEndDate() << endl; // Print start and end dates
    cout << "Type : " << type << "   Status : " << status << endl << endl; // Print type and status
}

// Returns a string containing the details of the leave application
string LeaveApplication::getApplicationDetails()
{
    string combined = "\nApplication ID : " + to_string(applicationID);
    combined += "\n" + getStartDate() + " to " + getEndDate(); // Add start and end dates
    combined += "\nType : " + type + "  Status : " + status; // Add type and status
    return combined; // Return the formatted string
}

// Copy constructor to create a deep copy of another LeaveApplication object
LeaveApplication::LeaveApplication(const LeaveApplication& other)
{
    type = other.type;                 // Copy leave type
    reason = other.reason;             // Copy reason for leave
    leaveStart = other.leaveStart;     // Copy start date
    leaveEnd = other.leaveEnd;         // Copy end date
    address = other.address;           // Copy address
    status = other.status;             // Copy status
    approvalDate = other.approvalDate; // Copy approval date
    applicationDate = other.applicationDate; // Copy application date
    applicationID = other.applicationID; // Copy application ID
    comments = other.comments;         // Copy comments
    this->approvalByDirector = other.approvalByDirector; // Copy director approval status
    leave = other.leave ? other.leave->clone() : nullptr; // Clone the leave object if it exists
}

// Returns the application ID
//int LeaveApplication::getApplicationID() const
//{
//    return applicationID; // Return the application ID
//}

// Retrieves the type of leave
string LeaveApplication::getType() const
{
    return type; // Return the leave type
}

// Retrieves the status of the leave application
string LeaveApplication::getStatus() const
{
    return status; // Return the status
}

// Retrieves the start date of the leave
string LeaveApplication::getStartDate() const
{
    return leaveStart; // Return the start date
}

// Retrieves the end date of the leave
string LeaveApplication::getEndDate() const
{
    return leaveEnd; // Return the end date
}

// Updates the status of the leave application
void LeaveApplication::setStatus(const string& newStatus)
{
    status = newStatus; // Set the new status
}

// Sets the approval date of the leave application
void LeaveApplication::setApprovalDate(string date)
{
    approvalDate = date; // Set the approval date
}

// Updates the comments for the leave application
void LeaveApplication::setComments(string comments)
{
    this->comments = comments; // Update the comments
}

// Retrieves the comments associated with the leave application
//string LeaveApplication::getComments()
//{
//    return comments; // Return the comments
//}

// Saves the leave application details to a file
void LeaveApplication::saveToFile()
{
    ofstream attFile("leaveApplications.txt", ios::out | ios::app); // Open file for writing

    if (!attFile) // Check if file opened successfully
    {
        cerr << "Error: Could not open file Leaves for writing." << endl;
        return; // Exit the function if file open fails
    }

    // Write leave application details to the file in a formatted manner
    attFile << "@" << emp->getID() << "|" << to_string(applicationID) << "|" << applicationDate << "|"
        << approvalDate << "|" << status << "|" << type << "|" << address << "|" << reason << "|"
        << leaveStart << "|" << leaveEnd << "|" << comments << "|"
        << to_string(leave->getLeaveID()) << "|" << to_string(approvalByDirector) << "$" << endl;

    attFile.close(); // Close the file
}

// Destructor to clean up memory
LeaveApplication::~LeaveApplication()
{
    leave = nullptr; // Nullify the leave pointer
    emp = nullptr;   // Nullify the employee pointer
}
