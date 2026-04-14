#include <iostream>     // Include for input/output operations
#include <string>        // Include for string manipulation
#include "System.h"      // Include the header file for the System class
#include "Employee.h"    // Include the header file for the Employee class
#include "Guard.h"       // Include the header file for the Guard class
#include "Director.h"    // Include the header file for the Director class
//#include "OutstandingLeaves.h" // Include the header file for OutstandingLeaves class
#include <sstream>       // Include for string stream operations
#include <fstream>       // Include for file input/output operations
using namespace std;

// Function to create a `time_t` object from a date string in the format "dd/mm/yyyy"
time_t createTime1(const string& dateStr)
{
    tm date = {};            // Initialize a `tm` structure to hold the parsed date
    stringstream ss(dateStr); // Create a string stream to parse the date string
    string token;             // Variable to hold each part of the date
    // Extract the day, month, and year from the string
    getline(ss, token, '/');            // Get the day part
    date.tm_mday = stoi(token);         // Convert it to an integer
    getline(ss, token, '/');            // Get the month part
    date.tm_mon = stoi(token) - 1;      // Convert to integer and adjust for 0-based indexing
    getline(ss, token);                 // Get the year part
    date.tm_year = stoi(token) - 1900;  // Convert to integer and adjust for `tm_year` (years since 1900)

    // Convert the `tm` structure to `time_t` and return it
    return mktime(&date);
}

// Function to validate if a date string is in the correct format "dd/mm/yyyy"
bool isValidDateFormat(const string& dateStr)
{
    // Check if the date string has the correct size and format at specific positions
    if (dateStr.size() != 10 || dateStr[2] != '/' || dateStr[5] != '/')
    {
        return false; // Invalid format
    }

    // Extract substrings for day, month, and year
    string dayStr = dateStr.substr(0, 2);   // Day (first two characters)
    string monthStr = dateStr.substr(3, 2); // Month (next two characters after '/')
    string yearStr = dateStr.substr(6, 4);  // Year (last four characters)

    int day, month, year; // Variables to store converted values
    try
    {
        // Convert the substrings to integers
        day = stoi(dayStr);
        month = stoi(monthStr);
        year = stoi(yearStr);
    }
    catch (...)
    {
        return false; // Return false if conversion fails (e.g., non-numeric characters)
    }

    // Validate the ranges of day, month, and year
    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1900)
    {
        return false; // Invalid range
    }

    // Define the number of days in each month (non-leap year by default)
    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    // Adjust for February in a leap year
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)))
    {
        daysInMonth[1] = 29; // Set February to 29 days in a leap year
    }

    // Validate the day against the number of days in the given month
    if (day > daysInMonth[month - 1])
    {
        return false; // Day exceeds the maximum for the month
    }

    // Return true if all checks pass
    return true;
}


int main()
{
    // Create instances of the System and OutstandingLeaves classes
    System* s1 = new System();
    // OutstandingLeaves* outstandingLeaves = new OutstandingLeaves();

     // Load system data from files and populate outstanding leave data
    s1->loadSystemData();
    //s1->populateOutstandingLeaves(outstandingLeaves);

    while (1)
    {
        char position;
        // Prompt the user to select their role or exit the program
        cout << "\nEnter position : \nPress 1 if you are an EMPLOYEE \nPress 2 if you are the DIRECTOR \nPress 3 if you are a GUARD\nPress 0 to exit\nOption : ";
        cin >> position;

        cin.ignore();
        if (position == '0') // Exit condition
        {
            break;
        }

        if (position == '1') // Employee operations
        {
            int id;

            // Ask for employee ID
            cout << "Enter Employee ID : ";
            cin >> id;
            cin.ignore();
            // Find the employee based on ID
            Employee* emp = s1->findEmployee(id);

            if (emp) // If the employee exists
            {
                cout << "                                      NOTIFICATIONS                                       " << endl;
                emp->showNotifications(); // Display notifications for the employee

                cout << "\n\n\nWelcome " << emp->getName();
            }
            else
            {
                // If employee does not exist, prompt again
                cout << "Employee doesn't exist, try again please" << endl << endl;
                continue;
            }

            // Employee menu
            while (1)
            {
                char option;
                // Display employee options
                cout << "\nChoose function to perform (1-6) : \n1. Apply for leave \n2. Check Recent Attendance \n3. Check all Attendance \n4. Check Leave Balance\n5. Display All Leaves\n";
                if (emp->checkIfSupervisor())
                {
                    cout << "6. Manage Leave Approval\nEnter 0 to leave the System\nOption : ";
                }
                else
                {
                    cout << "Enter 0 to leave the System\nOption : ";
                }
                cin >> option;
                cin.ignore();
                cout << endl;
                if (option == '0')
                {
                    break;
                }
                if (option == '1') // Apply for leave
                {
                    // Handle leave application
                    char input;
                    string type, leaveStart, leaveEnd, reason, address;
                    time_t start, end;
                    Leave* leave = nullptr;

                    //Select leave type
                    while (1)
                    {
                        cout << "\nSelect type of leave \n1. casual \n2. earned \n3. official Leave \n4. unpaid\n ";
                        cin >> input;
                        cin.ignore();
                        if (input == '1')
                        {
                            type = "casual";
                            break;
                        }
                        else if (input == '2')
                        {
                            type = "earned";
                            break;
                        }
                        else if (input == '3')
                        {
                            type = "official";
                            break;
                        }
                        else if (input == '4')
                        {
                            type = "unpaid";
                            break;
                        }
                        else
                        {
                            cout << "\nYou selected the wrong type. Please try again " << endl << endl;
                        }
                    }
                    // Get leave details
                    cout << "\nEnter reason of leave : ";
                    getline(cin, reason);
                    cout << "\nEnter address : ";
                    getline(cin, address);
                    while (1)
                    {
                        // Prompt for leave start and end dates
                        cout << "\nPlease enter dates in the following formats, dd/mm/yyyy\n";
                        while (1)
                        {
                            cout << "\nEnter leave start date : ";
                            cin >> leaveStart;
                            if (isValidDateFormat(leaveStart))
                            {
                                break;
                            }
                            else
                            {
                                cout << "\nPlease enter the date in correct format" << endl;
                            }
                        }
                        while (1)
                        {
                            cout << "\nEnter leave end date : ";
                            cin >> leaveEnd;
                            if (isValidDateFormat(leaveEnd))
                            {
                                break;
                            }
                            else
                            {
                                cout << "\nPlease enter the date in correct format" << endl;
                            }
                        }
                        start = createTime1(leaveStart);
                        end = createTime1(leaveEnd);
                        // Ensure the end date is later than the start date
                        if (difftime(end, start) > 0)
                        {
                            break;
                        }
                        else
                        {
                            cout << "End date cannot be earlier than the start date. Please enter the dates again." << endl;
                        }
                    }
                    // Calculate the duration of the leave in days
                    double secondsDifference = difftime(end, start);
                    int daysDifference = static_cast<int>(secondsDifference / (60 * 60 * 24)) + 1;

                    // Validate leave duration for casual leaves
                    if (type == "casual" && daysDifference > 4)
                    {
                        cout << "\nCasual leave for more than 4 days cannot be applied" << endl;
                        continue;
                    }

                    // Add the leave application to outstanding leaves
                   // outstandingLeaves->addLeaveApplication(emp->applyForLeave(type, reason, start, end, address));
                    emp->applyForLeave(type, reason, start, end, address);
                    continue;
                }
                else if (option == '2') // Display recent attendance
                {
                    emp->displayRecentAttendance();
                    continue;
                }
                else if (option == '3')  // Display all attendance
                {
                    emp->displayAllAttendance();
                    continue;
                }
                else if (option == '4') // Check leave balance
                {
                    cout << emp->viewLeaves();
                    continue;
                }
                else if (option == '5')  // Display all leaves
                {
                    emp->viewAllLeaves();
                    continue;
                }
                else if (option == '6')  // leave Approval
                {
                    emp->viewPendingLeaves();
                    continue;
                }
                else
                {
                    cout << "\nYou entered the wrong option. Please try again" << endl;
                }
            }
        }
        else if (position == '2')  // Check if the position is 'Director'
        {
            int id;
            cout << "Enter Director ID : ";
            cin >> id;

            Director* dir = s1->findDirector(id);  // Find the director object using the entered ID

            if (dir)  // If the director exists
            {
                char option;

                cout << "\n\nWelcome Director " << dir->getName();  // Greet the director by name

                while (1) {
                    // Display options for the director
                    cin.ignore();
                    cout << "\nSelect 1 if you want to approve any leave.\nSelect 2 if you want to generate a report\nSelect 3 to Exit\nOption : ";
                    cin >> option;
                    if (option == '1')
                    {
                        dir->viewPendingLeaves();  // Display pending leave requests
                        continue;
                    }
                    else if (option == '2')
                    {
                        char option1 = 'a';  // Placeholder option for nested menu
                        while (option != '5')  // Continue until exit option is selected
                        {
                            // Display reporting options
                            cout << "\nSelect your report\nPress 1 to generate report of employees whose attendance for a month is less than a given percenetage" << endl;
                            cout << "Press 2 to generate report of employees with outstanding leaves\nPress 3 to generate report of attendnace details for an employye\nPress 4 to generate report of leave details for an employee\nPress 5 to exit\nOption : ";
                            cin >> option1;
                            if (option1 == '1')
                            {
                                // Generate report for low attendance
                                string percentage1;
                                cout << "\nEnter percentage : ";
                                cin >> percentage1;
                                int percentage = stoi(percentage1);
                                string month;
                                cout << "\nEnter month : ";
                                cin >> month;
                                int year;
                                cout << "\nEnter year : ";
                                cin >> year;
                                Report* report = s1->generateLowAttendanceReport(month, year, percentage);
                                report->displayReport();
                                continue;
                            }
                            else if (option1 == '2')
                            {
                                // Generate report for outstanding leaves
                                Report* report = s1->generateOutstandingLeaveReport();
                                report->displayReport();
                                continue;
                            }
                            else if (option1 == '3')
                            {
                                // Generate attendance details report for an employee
                                int id;
                                Employee* emp = nullptr;
                                while (1)
                                {

                                    cout << "\nEnter the employee ID : ";
                                    cin >> id;
                                    emp = s1->findEmployee(id); // Find employee by ID
                                    if (emp != nullptr)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        cout << "\nEmployee with id " << id << " does not exist";
                                    }
                                }
                                char option;
                                while (1)
                                {
                                    cout << "\nSelect 1 if you want to generate recent month attendance report.\nSelect 2 if you want to generate the complete attendnace report\nOption : ";
                                    cin >> option;
                                    if (option == '1' || option == '2')
                                    {

                                        break;
                                    }
                                    else
                                    {
                                        cout << "\nEnter the correct option";
                                    }
                                }
                                Report* report = s1->generateAttendanceReport(option, emp);
                                report->displayReport();
                                continue;
                            }
                            else if (option1 == '4')
                            {
                                // Generate leave details report for an employee
                                int id;
                                Employee* emp = nullptr;
                                while (1)
                                {

                                    cout << "\nEnter the employee ID : ";
                                    cin >> id;
                                    emp = s1->findEmployee(id);
                                    if (emp != nullptr)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        cout << "\nEmployee with id " << id << " does not exist";
                                    }
                                }
                                Report* report = s1->generateEmpLeaveReport(emp);
                                report->displayReport();
                                continue;
                            }
                            else if (option1 == '5')
                            {
                                // Exit from reporting menu
                                break;
                            }
                            else
                            {
                                cout << "\nPlease select correct option\n";
                            }
                        }
                    }
                    else if (option == '3') {
                        // Exit from director menu
                        break;
                    }
                }
            }
            else
            {
                // Display error if director does not exist
                cout << "\nDirector doesnt exist, try again please\n";
                continue;
            }
        }
        else if (position == '3')  // Check if the position is 'Guard'
        {

            int id;

            cout << "Enter Guard ID : ";
            cin >> id;
            Guard* guard = s1->findGuard(id); // Find the guard object using the entered ID
            if (guard)
            {

                cout << "\nWelcome Guard " << guard->getName() << endl; // Greet the guard by name
                while (1) {
                    // Display options for the guard
                    char option;
                    cout << "\nPress 1 to mark checkin time.\nPress 2 to mark checkout time\nPress 3 to exit\nOption : ";
                    cin >> option;
                    if (option == '1' || option == '2')
                    {
                        int id_employee = 0;
                        while (1)
                        {

                            //  Employee* emp = s1->findEmployee(id_employee);  // Find employee by ID
                              //if (emp != nullptr)
                              //{
                            if (option == '1')
                            {
                                guard->markCheckInTime(); // Mark check-in time
                            }
                            else if (option == '2')
                            {
                                guard->markCheckOutTime(); // Mark check-out time
                            }
                            break;
                            //}
                           /* else
                            {
                                cout << "\nYou entered the wrong employee id. Please try again\n";
                            }*/
                        }
                    }
                    else if (option == '3') {
                        // Exit from guard menu

                        break;
                    }
                    else
                    {
                        // Invalid option selected
                        cout << "\nInvalid option. Please try again";
                        continue;
                    }
                }
            }
            else
            {
                // Display error if guard does not exist
                cout << "Guard doesnt exist, try again please\n";
                continue;
            }
        }
    }
    s1->saveState();
    delete s1;
    //  delete outstandingLeaves;
    return 0;
}