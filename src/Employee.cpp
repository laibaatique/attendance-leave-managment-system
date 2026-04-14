#include "Employee.h"  // Include the Employee class header
#include "Leave.h"     // Include the Leave class header for leave-related operations
#include "Notify.h"    // Include the Notify class header for notifications
#include <iostream>    // Include iostream for input/output operations
#include <fstream>     // Include fstream for file handling
#include <string>      // Include string for string manipulations
#include <vector>      // Include vector for dynamic array operations
#include"SupervisorApprovalProcessing.h"
#include <algorithm>   // Include algorithm for STL functions like find

using namespace std;

// Initialize static members for unique IDs
int Employee::count = 1;          // Tracks the total number of Employee objects
int Employee::notificationID = 1; // Tracks the unique ID for notifications

// Parameterized constructor to initialize an Employee with given attributes
Employee::Employee(const int id, const string& name, const string& cnic, Employee* supervisor)
    : AllWorkers(name, cnic)
{
    this->id = id;               // Assign employee ID
    count++;
    attendanceData = nullptr;    // Initialize attendance data pointer to nullptr
    this->supervisor = supervisor; // Assign the supervisor pointer
    leaveData = new LeaveData(id);
    role = nullptr;
}

// Constructor to initialize an Employee with auto-generated ID
Employee::Employee(const string& name, const string& cnic, Employee* supervisor)
    : AllWorkers(name, cnic)
{
    this->id = count;            // Assign the next available unique ID
    count++;                     // Increment the static count for next use
    leaveData = new LeaveData(id);
    role = nullptr;
    attendanceData = nullptr;    // Initialize attendance data pointer to nullptr
    this->supervisor = supervisor; // Assign the supervisor pointer
}


// Destructor to clean up dynamically allocated memory and clear lists
Employee::~Employee()
{

    attendanceData = nullptr;    // Nullify the attendance data pointer
    supervisor = nullptr;        // Nullify the supervisor pointer
    role = nullptr;
    for (auto& application : leaveApplications) {
        delete application;
    }
    leaveApplications.clear();

    subordinates.clear();

    // Delete and clear all dynamically allocated notifications
    for (auto& notification : notifications) {
        delete notification;
    }
    notifications.clear();
    delete leaveData;
}

// Adds a new notification for the employee
void Employee::setNotification(string message)
{
    Notify* newNotification = new Notify(notificationID, message); // Create a new notification
    notifications.push_back(newNotification);                     // Add the notification to the list
    notificationID++;                                              // Increment the notification ID for next use
}

// Displays all notifications for the employee
void Employee::showNotifications()
{
    if (notifications.empty()) // Check if there are no notifications
    {
        cout << "\nNo notifications"; // Display a message if the list is empty
        return;
    }

    // Iterate and display each notification
    for (auto* notification : notifications)
    {
        cout << endl << notification->getID() << ". " << notification->getNotification(); // Display notification ID and message
    }
}


// Adds a subordinate to the employee's list of subordinates
bool Employee::addSubordinate(Employee* emp)
{
    if (emp != nullptr)
    {
        try
        {
            subordinates.push_back(emp); // Add the subordinate to the list
            return true;
        }
        catch (const exception& e) // Catch any exceptions during the operation
        {
            cerr << e.what();
            return false; // Return false if an exception occurs
        }

    }
    return false;
}


void Employee::setApprovalRoleInterface(ApprovalRoleInterface* role)
{
    this->role = role;
}

ApprovalRoleInterface* Employee::getApprovalRoleInterface()
{
    return role;
}

// Method to view and process pending leave applications
void Employee::viewPendingLeaves()
{
    SupervisorApprovalProcessing* process = new SupervisorApprovalProcessing();
    role->approveLeave(process, this->id);
}

// Getter for the employee's leave data
LeaveData* Employee::getLeaveData()
{
    return leaveData; // Return the leave data associated with the employee
}


// Getter for the employee's attendance data
AttendanceData* Employee::getAttendnaceData()
{
    return this->attendanceData; // Return the attendance data associated with the employee
}

// Checks if the employee is a supervisor
bool Employee::checkIfSupervisor()
{
    // If the employee has no subordinates, they are not a supervisor
    if (subordinates.size() == 0)
    {
        return false; // Return false if the employee is not supervising anyone
    }
    return true; // Return true if the employee has subordinates
}

// Checks if the leave application meets the constraints (e.g., balance and duration)
bool Employee::checkConstraints(const string type, time_t start, time_t end)
{
    // Calculate the number of days between the start and end dates
    double secondsDiff = difftime(end, start);
    int daysDiff = static_cast<int>(secondsDiff / (24 * 3600)) + 1; // Convert seconds to days

    // Check constraints for casual leave
    if (type == "casual" || type == "Casual")
    {
        int balance = leaveData->calculateCasualLeaveBalance(); // Get the casual leave balance
        if (daysDiff > 4 || balance < daysDiff) // Check if leave exceeds the balance or allowed duration
        {
            cout << endl << "Casual Leave cannot be applied" << endl;
            return false; // Return false if constraints are not met
        }
    }
    // Check constraints for earned leave
    else if (type == "earned" || type == "Earned")
    {
        int balance = leaveData->calculateEarnedLeaveBalance(); // Get the earned leave balance
        if (balance < daysDiff) // Check if leave exceeds the balance
        {
            cout << endl << "Earned Leave cannot be applied" << endl;
            return false; // Return false if constraints are not met
        }
    }

    return true; // Return true if all constraints are met
}

// Applies for a leave and creates a leave application
LeaveApplication* Employee::applyForLeave(const string type, const string reason, time_t start, time_t end, const string address)
{
    LeaveApplication* newApplication = nullptr; // Initialize a new leave application

    // Check if the leave meets the constraints
    if (type == "casual" || type == "Casual" || type == "Earned" || type == "earned")
    {
        if (!checkConstraints(type, start, end))
        {
            return newApplication; // Return nullptr if constraints are not met
        }
    }

    // Create a new leave application and add it to the employee's list
    newApplication = new LeaveApplication(type, reason, start, end, address, this);
    leaveApplications.push_back(newApplication); // Add the application to the list
    return newApplication; // Return the newly created application
}

// Displays the recent attendance details for the employee
void Employee::displayRecentAttendance()
{
    float total = attendanceData->calculateHoursWorkedInMonth(); // Calculate total hours worked in the month
    if (total == 0)
    {
        cout << endl << "No attendance" << endl;
        return;
    }
    cout << "Total hours worked : " << total; // Display the total hours worked
    cout << "   Percentage : " << (total * 100) / 160 << endl; // Display the percentage of hours worked
    attendanceData->displayMonthlyAttendance(); // Display detailed monthly attendance
}

// Displays all attendance records for the employee
void Employee::displayAllAttendance()
{
    attendanceData->displayAllAttendance(); // Call the method to display all attendance data
}

// Generates a report content for the employee's outstanding leaves
string Employee::outstandingLeavesReportContent()
{
    string combined = ""; // Initialize the combined report content as an empty string

    // Iterate through leave applications to find pending ones
    for (auto* application : leaveApplications)
    {
        string status = application->getStatus(); // Get the status of the application
        if (status == "pending" || status == "Pending") // Check if the application is pending
        {
            // Add the application details to the report
            combined += to_string(id) + "  " + name + "  " + application->getStartDate() + "  " + application->getEndDate() + "  " + status + "\n";
        }
    }

    // Get outstanding leave details from attendance data
    string outstandingLeaves = attendanceData->getOutstandingLeaves();

    // Append the outstanding leave details to the report
    combined += "Outstanding Leaves for Employee " + to_string(id) + " : \n" + outstandingLeaves;
    if (outstandingLeaves == "") {
        combined += "None";
    }

    return combined; // Return the final report content
}



// Generates a low attendance report if the employee's attendance is below a given percentage for a specified month and year
string Employee::lowAttendanceReportContent(string month, int year, int percentage)
{
    // Calculate the total hours worked in the specified month and year
    float total = this->attendanceData->calculateHoursWorkedInGivenMonth(month, year);
    string combined = ""; // Initialize the report content

    // Check if the attendance percentage is below the given threshold
    if (((total * 100) / 160) < percentage)
    {
        // Add the employee's details to the report
        combined = to_string(id) + " " + name + " " + to_string(total)+" hrs";
    }
    return combined; // Return the report content
}

// Displays the details of all types of leaves for the employee
string Employee::viewLeaves() const
{
    // Initialize the report content with employee ID
    string content = "Employee ID : " + to_string(id) + "\n\n";

    // Add leave details
    content += "Casual Leaves : " + to_string(leaveData->getCasualLeaves());
    content += "\nCasual Leaves Left : " + to_string(leaveData->calculateCasualLeaveBalance());
    content += "\nEarned Leaves : " + to_string(leaveData->getEarnedLeaves());
    content += "\nEarned Leaves Left : " + to_string(leaveData->calculateEarnedLeaveBalance());
    content += "\nOfficial Leaves : " + to_string(leaveData->getOfficialLeaves());
    content += "\nUnpaid Leaves : " + to_string(leaveData->getUnpaidLeaves()) + "\n\n";
    return content;
}

// Generates a detailed leave report for the employee
string Employee::leaveDetailsReportContent()
{

    string content = viewLeaves();
    string leaveContent = "";
    // Add details of all pending leave applications
    for (auto* application : leaveApplications)
    {
        if (application->getStatus() == "Pending" || application->getStatus() == "pending")
        {
            leaveContent += application->getApplicationDetails() + "\n"; // Add application details
        }
    }

    if (leaveContent == "") {
        content += "\nNo pending Leaves";
    }
    else {
        content += "\nAll pending leave applications" + leaveContent;
    }

    return content; // Return the complete report content
}

// Displays details of all leave applications
void Employee::viewAllLeaves() const
{
    if (leaveApplications.size() == 0)
    {
        cout << endl << "No Leave Applications" << endl;
        return;
    }
    // Loop through all leave applications and display their details
    for (auto* application : leaveApplications)
    {
        application->displayApplicationDetails();
    }
}

// Generates a complete attendance report for the employee
string Employee::completeAttendanceReportContent()
{
    // Initialize the report with employee ID
    string content = "Employee ID : " + to_string(id) + "\n";

    string data = attendanceData->getCompleteAttendance();
    // Add complete attendance details
    if (data == "") {
        content += "No available records\n";
    }
    else {
        content += data;
    }
    return content; // Return the complete report content
}

// Generates a recent month's attendance report for the employee
string Employee::recentMonthAttendanceReportContent()
{
    // Initialize the report with employee ID
    string content = "Employee ID : " + to_string(id) + "\n";
    string data = attendanceData->getRecentMonthAttendance();
    // Add attendance details for the most recent month
    if (data == "") {
        content += "No available records\n";
    }
    else {
        content += data;
    }
    return content; // Return the report content
}

// Returns a reference to all leave applications of the employee
vector<LeaveApplication*>& Employee::getAllLeaveApplications()
{
    return leaveApplications; // Return the vector containing all leave applications
}

// Getter for the employee's supervisor
Employee* Employee::getSupervisor() const
{
    return supervisor; // Return the supervisor of the employee
}


// Retrieves the ID of the employee
int Employee::getID() const
{
    return this->id; // Return the employee's ID
}


// Saves the employee's data to appropriate files
bool Employee::saveDataToFile()
{
    // Save attendance records if they exist
    if (attendanceData->getAttendanceRecords().size() != 0)
    {
        attendanceData->saveToFile();
    }

    // Save each leave application to its file
    for (auto leave : leaveApplications)
    {
        leave->saveToFile();
    }

    ofstream attFile("notifications.txt", ios::out | ios::app);

    if (!attFile)
    {
        cerr << "Error: Could not open file Notifications for writing." << endl;
        return false;
    }
    attFile.close();

    // Save notifications if any exist
    if (notifications.size() != 0)
    {
        // Save notifications to the "notifications.txt" file
        ofstream ntFile("notifications.txt", ios::out | ios::app);

        if (!ntFile) // Check if the file opened successfully
        {
            cerr << "Error: Could not open file Employee for writing." << endl;
            return 0; // Return false on failure
        }

        ntFile << "#" << id; // Write employee ID to the file
        ntFile.close(); // Close the notifications file

        for (auto notifi : notifications)
        {
            notifi->saveToFile(); // Save each notification
        }

        // Save notifications to the "notifications.txt" file
        ofstream ntFile1("notifications.txt", ios::out | ios::app);

        if (!ntFile1) // Check if the file opened successfully
        {
            cerr << "Error: Could not open file Employee for writing." << endl;
            return 0; // Return false on failure
        }
        ntFile1 << "$" << endl; // Mark the end of notifications
        ntFile1.close(); // Close the notifications file

    }



    // Save employee details to the "Employee.txt" file
    ofstream empFile("employees.txt", ios::out | ios::app);

    if (!empFile) // Check if the file opened successfully
    {
        cerr << "Error: Could not open file Employee for writing." << endl;
        return 0; // Return false on failure
    }

    // Write employee details to the file
    empFile << "#" << to_string(id) << "|" << name << '|' << cnic << "|";
    if (supervisor == nullptr) // Check if the employee has a supervisor
    {
        empFile << "-"; // Write a placeholder if no supervisor
    }
    else
    {
        empFile << to_string(supervisor->getID()); // Write supervisor ID
    }
    // Save leave data details
    empFile << "|" << to_string(leaveData->getCasualLeaves()) << "|" << to_string(leaveData->getEarnedLeaves())
        << "|" << to_string(leaveData->getOfficialLeaves()) << "|" << to_string(leaveData->getUnpaidLeaves())
        << "|" << "$" << endl;

    empFile.close(); // Close the employee file
    return 1;        // Return true on successful save
}

// Loads the employee's data including attendance, leave applications, and notifications
void Employee::loadEmployeeData()
{
    // Load attendance data from the file
    attendanceData = new AttendanceData(id);
    attendanceData->loadAttendanceData();

    // Load leave applications and notifications
    loadLeaveApplications();
    loadNotifications();
}

//// Sets the leave data for the employee
//void Employee::setLeaveData(LeaveData* ld)
//{
//    this->leaveData = ld; // Assign the leave data pointer
//}

// Loads notifications for the employee from the "notifications.txt" file
void Employee::loadNotifications()
{
    ifstream notificationFile("notifications.txt");

    if (!notificationFile) // Check if the file opened successfully
    {
        cerr << "Error: Could not open notifications file." << endl;
        return;
    }

    string line;
    while (getline(notificationFile, line)) // Read the file line by line
    {
        size_t startPos = line.find('#') + 1;
        size_t endPos = line.find('@', startPos);
        int empID = stoi(line.substr(startPos, endPos - startPos));

        // Check if the notification belongs to this employee
        if (empID == this->id)
        {
            size_t recordStartPos = endPos + 1; //for first '@'
            while (recordStartPos < line.size()) {
                size_t nextRecordPos = line.find('@', recordStartPos);
                if (nextRecordPos == string::npos) //this means that '@' is not found
                {
                    nextRecordPos = line.find('$', recordStartPos); // end of line
                }

                string notificationRecord = line.substr(recordStartPos, nextRecordPos - recordStartPos);

                size_t notificationIDPos = notificationRecord.find('|');
                size_t contentPos = notificationRecord.find('|', notificationIDPos + 1);

                int notificationID = stoi(notificationRecord.substr(0, notificationIDPos));
                string notificationText = notificationRecord.substr(notificationIDPos + 1, contentPos - notificationIDPos - 1);


                // Create a new notification and add it to the list
                Notify* notification = new Notify(notificationID, notificationText);
                notifications.push_back(notification);
                recordStartPos = nextRecordPos + 1;

            }
            notificationID++;
        }
    }

    notificationFile.close(); // Close the notifications file
}


// Loads leave applications for the employee from the "leaveApplications.txt" file
void Employee::loadLeaveApplications()
{
    ifstream leaveFile("leaveApplications.txt");

    if (!leaveFile) // Check if the file opened successfully
    {
        cerr << "Error: Could not open leave applications file." << endl;
        return;
    }

    string line;
    while (getline(leaveFile, line)) {
        vector<size_t> delimiters; // Stores indexes of all delimiters
        delimiters.push_back(line.find('@')); // Start position of the employee data

        // Find all '|' delimiters
        size_t pos = 0;
        while ((pos = line.find('|', pos)) != string::npos) {
            delimiters.push_back(pos);
            pos++; // Move to the next character after '|'
        }

        delimiters.push_back(line.find('$')); // End position of the object

        // Extract employee ID
        size_t startPos = delimiters[0] + 1; // After '@'
        size_t endPos = delimiters[1];       // First '|'
        int empID = stoi(line.substr(startPos, endPos - startPos));

        if (empID == this->getID()) {
            // Extract all other fields using delimiter indexes
            int applicationID = std::stoi(line.substr(delimiters[1] + 1, delimiters[2] - delimiters[1] - 1));
            string applicationDate = line.substr(delimiters[2] + 1, delimiters[3] - delimiters[2] - 1);
            string approvalDate = line.substr(delimiters[3] + 1, delimiters[4] - delimiters[3] - 1);
            string status = line.substr(delimiters[4] + 1, delimiters[5] - delimiters[4] - 1);
            string type = line.substr(delimiters[5] + 1, delimiters[6] - delimiters[5] - 1);
            string address = line.substr(delimiters[6] + 1, delimiters[7] - delimiters[6] - 1);
            string reason = line.substr(delimiters[7] + 1, delimiters[8] - delimiters[7] - 1);
            string leaveStart = line.substr(delimiters[8] + 1, delimiters[9] - delimiters[8] - 1);
            string leaveEnd = line.substr(delimiters[9] + 1, delimiters[10] - delimiters[9] - 1);
            string comments = line.substr(delimiters[10] + 1, delimiters[11] - delimiters[10] - 1);
            int leaveID = std::stoi(line.substr(delimiters[11] + 1, delimiters[12] - delimiters[11] - 1));
            bool approvalByDirector = stoi(line.substr(delimiters[12] + 1, delimiters[13] - delimiters[12] - 1)) == 1;

            // Create a LeaveApplication object
            LeaveApplication* leaveApplication = new LeaveApplication(applicationID, applicationDate, approvalDate, status, type, address, reason, leaveStart, leaveEnd, comments, approvalByDirector, this);

            leaveApplications.push_back(leaveApplication);
        }
    }

    leaveFile.close(); // Close the leave applications file
}



vector<Employee*> Employee::getSubordinates()
{
    return subordinates;
}