#include "System.h"
#include "Report.h"
#include "AllWorkers.h"
#include"LeaveData.h"
#include "Employee.h"
#include "Guard.h"
#include "Director.h"
#include <iostream>
#include <algorithm>
#include <fstream>
using namespace std;


// Destructor for the System class
System::~System()
{
    // Clean up dynamically allocated worker objects
    for (auto& worker : allWorkers) {
        delete worker; // Free memory for each worker
    }
    allWorkers.clear(); // Clear the container after deletion

    // Clean up dynamically allocated report objects
    for (auto& report : allReports) {
        delete report; // Free memory for each report
    }
    allReports.clear(); // Clear the container after deletion
}

// Method to display all reports stored in the system
//void System::showAllReports()
//{
//    cout << "Displaying all reports:" << endl;
//    for (auto report : allReports) // Iterate through all reports
//    {
//        report->displayReport(); // Call displayReport() on each report
//    }
//}

// Method to find an employee by their ID
Employee* System::findEmployee(int id)
{
    for (auto* worker : allWorkers) // Iterate through all workers
    {
        Employee* emp = dynamic_cast<Employee*>(worker);
        if (emp && emp->getID() == id) { // Match found if ID matches
            return emp; // Return pointer to the matching Employee
        }
    }
    return nullptr; // Return nullptr if no match is found
}

// Method to find a director by their ID
Director* System::findDirector(int id)
{
    for (auto* worker : allWorkers) // Iterate through all workers
    {
        Director* dir = dynamic_cast<Director*>(worker);
        if (dir && dir->getID() == id) { // Match found if ID matches
            return dir; // Return pointer to the matching Director
        }
    }
    return nullptr; // Return nullptr if no match is found
}

// Method to find a guard by their ID
Guard* System::findGuard(int id)
{
    for (auto* worker : allWorkers) // Iterate through all workers
    {
        Guard* guard = dynamic_cast<Guard*>(worker);
        if (guard && guard->getID() == id) { // Match found if ID matches
            return guard; // Return pointer to the matching Guard
        }
    }
    return nullptr; // Return nullptr if no match is found
}

// Method to display details of all guards in the system
//void System::showAllGuards()
//{
//    cout << "Displaying all guards:" << endl;
//    for (auto* worker : allWorkers) // Iterate through all workers
//    {
//        Guard* guard = dynamic_cast<Guard*>(worker);
//        if (guard) {
//            guard->displayGuardDetails(); // Call displayGuardDetails() for each guard
//        }
//    }
//}

// Method to display details of the director
//void System::showDirector()
//{
//    cout << "Displaying director:" << endl;
//    for (auto* worker : allWorkers) // Iterate through all workers
//    {
//        Director* director = dynamic_cast<Director*>(worker);
//        if (director) {
//            director->displayDirectorDetails(); // Call displayDirectorDetails() for the director
//        }
//    }
//}

// Method to generate an attendance report for an employee
Report* System::generateAttendanceReport(char option, Employee* emp)
{
    Report* report = new Report(); // Create a new Report object

    // Generate the report based on the selected option
    if (option == '1') {
        report->setContent(emp->recentMonthAttendanceReportContent()); // Recent month attendance report
    }
    else if (option == '2') {
        report->setContent(emp->completeAttendanceReportContent()); // Complete attendance report
    }
    return report; // Return the generated report
}

// Method to generate a report for employees with outstanding leaves
Report* System::generateOutstandingLeaveReport()
{
    string content = ""; // Initialize report content
    for (auto* worker : allWorkers) // Iterate through all workers
    {
        Employee* emp = dynamic_cast<Employee*>(worker);
        if (emp) {
            content += emp->outstandingLeavesReportContent() + "\n"; // Add each employee's leave data
        }
    }

    Report* report = new Report(content); // Create a new Report object with the content
    return report; // Return the generated report
}


// Method to generate an employee's leave report
// Takes an Employee pointer and generates a report of their leave details
Report* System::generateEmpLeaveReport(Employee* emp)
{
    // Create a new Report object with the employee's leave details
    Report* report = new Report(emp->leaveDetailsReportContent());
    return report; // Return the generated report
}

// Method to generate a low attendance report for multiple employees
// Filters employees based on a specified month, year, and attendance percentage
Report* System::generateLowAttendanceReport(string month, int year, int percentage)
{
    string content = ""; // Initialize content for the report

    // Iterate through all workers to find employees
    for (auto* worker : allWorkers)
    {
        Employee* emp = dynamic_cast<Employee*>(worker); // Check if the worker is an Employee
        if (emp)
        {
            // Append low attendance details for each employee who meets the criteria
            content += emp->lowAttendanceReportContent(month, year, percentage);
            content += "\n";
        }
    }

    // Create a new Report object with the collected content
    Report* report = new Report(content);
    return report; // Return the generated report
}

// Method to save the current state of the system to files
// Clears and writes data for attendance, leave applications, notifications, and workers
void System::saveState()
{
    // Clear and prepare files for writing
    ofstream attFile1("attendance.txt", ios::out | ios::trunc);
    attFile1.close();
    ofstream attFile("leaveApplications.txt", ios::out | ios::trunc);
    attFile.close();
    ofstream ntFile("notifications.txt", ios::out | ios::trunc);
    ntFile.close();
    ofstream empFile("employees.txt", ios::out | ios::trunc);
    empFile.close();
    ofstream empFile1("guards.txt", ios::out | ios::trunc);
    empFile1.close();
    ofstream repFile("reports.txt", ios::out | ios::trunc);
    repFile.close();


    // Save data for all workers
    for (auto* worker : allWorkers)
    {
        worker->saveDataToFile();
    }

    // Save all reports to their respective file
    for (auto report : allReports)
    {
        report->saveToFile();
    }
}

//// Method to populate outstanding leave applications into a given container
//// Filters pending leave applications for employees
//void System::populateOutstandingLeaves(OutstandingLeaves* outstandingLeaves)
//{
//    // Iterate through all workers to find employees
//    for (auto* worker : allWorkers)
//    {
//        Employee* employee = dynamic_cast<Employee*>(worker); // Check if the worker is an Employee
//        if (!employee)
//        {
//            continue; // Skip if not an Employee
//        }
//
//        // Retrieve all leave applications for the employee
//        const vector<LeaveApplication*>& leaveApplications = employee->getAllLeaveApplications();
//
//        // Filter and add only pending leave applications
//        for (auto* application : leaveApplications)
//        {
//            if (application->getStatus() == "pending" || application->getStatus() == "Pending")
//            {
//                outstandingLeaves->addLeaveApplication(application);
//            }
//        }
//    }
//}

// Method to load reports from a file into the system
void System::loadReports()
{
    ifstream reportFile("reports.txt"); // Open the reports file for reading
    if (!reportFile)
    {
        std::cerr << "Error: Could not open Reports file for reading." << std::endl;
        return; // Exit the method if the file cannot be opened
    }

    string line;
    while (getline(reportFile, line)) // Read file line by line
    {
        // Skip empty lines or lines that do not start with '#'
        if (line.empty() || line[0] != '#') continue;

        // Extract report fields based on delimiters
        size_t idPos = line.find('|');
        size_t datePos = line.find('|', idPos + 1);
        size_t contentPos = line.find('$');

        // Validate line structure
        if (idPos == string::npos || contentPos == string::npos)
        {
            cerr << "Error: Malformed line in Reports file: " << line << endl;
            continue; // Skip malformed lines
        }

        // Parse report ID, date, and content
        int reportID = stoi(line.substr(1, idPos - 1));
        string date = line.substr(idPos + 1, datePos - idPos - 1);
        string content = line.substr(datePos + 1, contentPos - datePos - 1);

        // Create a new Report object with the parsed data
        Report* newReport = new Report(reportID, date, content);

        // Add the report to the system
        allReports.push_back(newReport);
    }
    reportFile.close(); // Close the file
}


// Method to load system data from files
// Reads employee, guard, and director data from respective files and initializes objects
void System::loadSystemData()
{
    // Load employee data
    ifstream empFile("employees.txt"); // Open the employee file
    if (!empFile)
    {
        cerr << "Error: Could not open Employee file for reading." << endl;
        return; // Exit if file cannot be opened
    }

    string line;
    while (getline(empFile, line)) // Read each line from the employee file
    {
        // Skip empty lines or lines that do not start with '#'
        if (line.empty() || line[0] != '#') continue;

        // Find positions of delimiters for parsing
        size_t idPos = line.find('|');
        size_t namePos = line.find('|', idPos + 1);
        size_t cnicPos = line.find('|', namePos + 1);
        size_t supervisorPos = line.find('|', cnicPos + 1);
        size_t casualPos = line.find('|', supervisorPos + 1);
        size_t earnedPos = line.find('|', casualPos + 1);
        size_t officialPos = line.find('|', earnedPos + 1);
        size_t unpaidPos = line.find('|', officialPos + 1);

        // Parse employee data
        int id = stoi(line.substr(1, idPos - 1));
        string name = line.substr(idPos + 1, namePos - idPos - 1);
        string cnic = line.substr(namePos + 1, cnicPos - namePos - 1);
        string supervisorStr = line.substr(cnicPos + 1, supervisorPos - cnicPos - 1);
        int casualLeaves = stoi(line.substr(supervisorPos + 1, casualPos - supervisorPos - 1));
        int earnedLeaves = stoi(line.substr(casualPos + 1, earnedPos - casualPos - 1));
        int officialLeaves = stoi(line.substr(earnedPos + 1, officialPos - earnedPos - 1));
        int unpaidLeaves = stoi(line.substr(officialPos + 1, unpaidPos - officialPos - 1));

        // Resolve the supervisor (if any)
        Employee* supervisor = nullptr;
        if (supervisorStr != "-") // Check if a supervisor is assigned
        {
            int supervisorID = stoi(supervisorStr);

            // Search for the supervisor in the list of all workers
            auto it = find_if(allWorkers.begin(), allWorkers.end(), [supervisorID](AllWorkers* worker) {
                Employee* employee = dynamic_cast<Employee*>(worker);
                return employee && employee->getID() == supervisorID;
                });

            if (it != allWorkers.end())
            {
                supervisor = dynamic_cast<Employee*>(*it);
                if (!supervisor)
                {
                    cerr << "Error: Supervisor found but is not an Employee." << std::endl;
                    continue;
                }
            }
            else
            {
                cerr << "Error: Supervisor with ID " << supervisorID << " not found in the system." << std::endl;
                continue;
            }
        }

        // Create a new Employee object
        Employee* newEmployee = new Employee(id, name, cnic, supervisor);

        // Load additional employee data
        newEmployee->loadEmployeeData();

        // Assign leave data to the employee
        LeaveData* ld = newEmployee->getLeaveData();
        ld->setLeaves(officialLeaves, earnedLeaves, officialLeaves, unpaidLeaves);
        /*new LeaveData(casualLeaves, earnedLeaves, officialLeaves, unpaidLeaves,newEmployee->getID());
    newEmployee->setLeaveData(ld);*/

    // Add the employee to the list of all workers
        allWorkers.push_back(newEmployee);
    }
    empFile.close(); // Close the employee file

    // Load guard data
    ifstream gFile("guards.txt"); // Open the guard file
    if (!gFile)
    {
        cerr << "Error: Could not open Guard file for reading." << endl;
        return;
    }

    while (getline(gFile, line)) // Read each line from the guard file
    {
        // Skip empty lines or lines that do not start with '#'
        if (line.empty() || line[0] != '#') continue;

        // Find positions of delimiters for parsing
        size_t gidPos = line.find('|');
        size_t gnamePos = line.find('|', gidPos + 1);
        size_t gcnicPos = line.find('|', gnamePos + 1);
        size_t gdutyPos = line.find('|', gcnicPos + 1);

        // Parse guard data
        int id = stoi(line.substr(1, gidPos - 1));
        string name = line.substr(gidPos + 1, gnamePos - gidPos - 1);
        string cnic = line.substr(gnamePos + 1, gcnicPos - gnamePos - 1);
        bool onDuty = stoi(line.substr(gcnicPos + 1, gdutyPos - gcnicPos - 1));

        // Create a new Guard object
        Guard* newGuard = new Guard(id, name, cnic, onDuty);
        if (onDuty == true)
        {
            newGuard->setOnDutyTrue(this);
        }
        // Add the guard to the list of all workers
        allWorkers.push_back(newGuard);
    }
    gFile.close(); // Close the guard file

    // Load director data
    ifstream dFile("director.txt"); // Open the director file
    if (!dFile)
    {
        cerr << "Error: Could not open Director file for reading." << endl;
        return;
    }

    while (getline(dFile, line)) // Read each line from the director file
    {
        // Skip empty lines or lines that do not start with '#'
        if (line.empty() || line[0] != '#') continue;

        // Find positions of delimiters for parsing
        size_t didPos = line.find('|');
        size_t dnamePos = line.find('|', didPos + 1);
        size_t dcnicPos = line.find('$', dnamePos + 1);

        // Parse director data
        int id = stoi(line.substr(1, didPos - 1));
        string name = line.substr(didPos + 1, dnamePos - didPos - 1);
        string cnic = line.substr(dnamePos + 1, dcnicPos - dnamePos - 1);

        // Create a new Director object
        Director* dir = new Director(id, name, cnic, this, this);

        // Add the director to the list of all workers
        allWorkers.push_back(dir);
    }
    dFile.close(); // Close the director file

    loadSubordinates();
    loadReports();
}


void System::loadSubordinates()
{
    for (auto* worker : allWorkers)
    {
        Employee* emp = dynamic_cast<Employee*>(worker); // Check if the worker is an Employee
        if (emp && emp->getSupervisor() != nullptr) // Check if the employee has a supervisor
        {
            int supervisorID = emp->getSupervisor()->getID();
            Employee* supervisor = findEmployee(supervisorID);
            if (supervisor)
            {
                if (supervisor->getApprovalRoleInterface() == nullptr)
                {
                    supervisor->setApprovalRoleInterface(this);
                    // supervisor->setOutstandingLeavesInterface(this);
                }
                supervisor->addSubordinate(emp); // Add the employee as a subordinate to their supervisor
            }
            else
            {
                cerr << "Warning: Supervisor with ID " << supervisorID << " not found for employee " << emp->getID() << endl;
            }
        }
    }
}


bool System::markCheckIn(int empID, int guardID)
{
    Employee* emp = findEmployee(empID);
    if (emp == nullptr)
    {
        cout << "Employee not found";
        return false;
    }
    return emp->getAttendnaceData()->markCheckIn(guardID);
}

bool System::markCheckOut(int empID)
{
    Employee* emp = findEmployee(empID);
    if (emp == nullptr)
    {
        cout << "Employee not found";
        return false;
    }
    return emp->getAttendnaceData()->markCheckout();
}


//vector<LeaveApplication*> System::showOutStandingLeaves()
//{
//    vector<LeaveApplication*> directorApplications;
//
//    // Iterate over all workers
//    for (auto worker : allWorkers) {
//        // Check if the worker is an Employee
//        Employee* employee = dynamic_cast<Employee*>(worker);
//        if (employee) {
//            // Check each application of the employee
//            vector<LeaveApplication*> applications = employee->getAllLeaveApplications();
//            if (!applications.empty()) { // Check if the vector is not empty
//                for (auto application : applications) { // Iterate directly over the vector
//                    // Filter applications that require director approval
//                    if (application->getApprovalByDirector()&&(application->getStatus()=="Pending"||application->getStatus()=="pending")) {
//                        directorApplications.push_back(application);
//                    }
//                }
//            }
//        }
//    }
//
//    // If no applications require director approval, exit the method
//    if (directorApplications.empty()) {
//        std::cout << "No applications require director approval.\n";
//        return directorApplications;
//    }
//
//    return directorApplications;    
//}
//
//vector<LeaveApplication*> System::showOutStandingLeaves(int id)
//{
//    vector<LeaveApplication*> subordinateApplications;
//
//    // Find the employee with the given ID
//    Employee* supervisor = findEmployee(id);
//    if (!supervisor) {
//        cout << "Supervisor with ID " << id << " not found.\n";
//        return subordinateApplications;
//    }
//
//    // Check if the employee is a supervisor
//    if (!supervisor->checkIfSupervisor()) {
//        cout << "Employee with ID " << id << " is not a supervisor.\n";
//        return subordinateApplications;
//    }
//
//    // Iterate over the subordinates of the supervisor
//    vector<Employee*> subordinates = supervisor->getSubordinates();
//    for (auto subordinate : subordinates) {
//        if (subordinate) {
//            // Get all leave applications of the subordinate
//            vector<LeaveApplication*> applications = subordinate->getAllLeaveApplications();
//            if (!applications.empty()) { // Check if the vector is not empty
//                for (auto application : applications) { // Iterate directly over the vector
//                    // Filter applications that are pending and not approved by the director
//                    if (!application->getApprovalByDirector() &&(application->getStatus() == "Pending" || application->getStatus() == "pending")) {
//                        subordinateApplications.push_back(application);
//                    }
//                }
//            }
//        }
//    }
//
//    // If no applications are found, print a message
//    if (subordinateApplications.empty()) {
//        cout << "No pending leave applications for supervisor with ID " << id << ".\n";
//    }
//
//    return subordinateApplications;
//}


void System::approveLeave(ApprovalProcessingInterface* process, int id)
{
    this->process = process;

    vector<LeaveApplication*> matchedApplications;

    if (id == 0)
    {

        // Iterate over all workers
        for (auto worker : allWorkers) {
            // Check if the worker is an Employee
            Employee* employee = dynamic_cast<Employee*>(worker);
            if (employee) {
                // Check each application of the employee
                vector<LeaveApplication*> applications = employee->getAllLeaveApplications();
                if (!applications.empty()) { // Check if the vector is not empty
                    for (auto application : applications) { // Iterate directly over the vector
                        // Filter applications that require director approval
                        if (application->getApprovalByDirector() && (application->getStatus() == "Pending" || application->getStatus() == "pending")) {
                            matchedApplications.push_back(application);
                        }
                    }
                }
            }
        }

        // If no applications require director approval, exit the method
        if (matchedApplications.empty()) {
            cout << "\nNo applications require director approval.\n";
            return;
        }

    }
    else if (id != 0)
    {

        // Find the employee with the given ID
        Employee* supervisor = findEmployee(id);
        if (!supervisor) {
            cout << "Supervisor with ID " << id << " not found.\n";
            return;
        }

        // Check if the employee is a supervisor
        if (!supervisor->checkIfSupervisor()) {
            cout << "Employee with ID " << id << " is not a supervisor.\n";
            return;
        }

        // Iterate over the subordinates of the supervisor
        vector<Employee*> subordinates = supervisor->getSubordinates();
        for (auto subordinate : subordinates) {
            if (subordinate) {
                // Get all leave applications of the subordinate
                vector<LeaveApplication*> applications = subordinate->getAllLeaveApplications();
                if (!applications.empty()) { // Check if the vector is not empty
                    for (auto application : applications) { // Iterate directly over the vector
                        // Filter applications that are pending and not approved by the director
                        if (!application->getApprovalByDirector() && (application->getStatus() == "Pending" || application->getStatus() == "pending")) {
                            matchedApplications.push_back(application);
                        }
                    }
                }
            }
        }

        // If no applications are found, print a message
        if (matchedApplications.empty()) {
            cout << "\nNo pending leave applications for supervisor with ID " << id << ".\n";
        }
    }
    process->approveLeave(matchedApplications);
}