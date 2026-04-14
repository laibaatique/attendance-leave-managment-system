#include "Attendance.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>
#include <iomanip>

time_t convertToTimeT(const string& timeStr)
{
    // Converts a time string (HH:mm) to a time_t object
    struct tm tmTime = {};                  // Initialize a tm structure
    stringstream ss(timeStr);               // Create a stringstream from the time string
    ss >> get_time(&tmTime, "%H:%M");       // Parse the time string in HH:mm format
    tmTime.tm_year = 70;                    // Set year to 1970 (default)
    tmTime.tm_mon = 0;                      // Set month to January (default)
    tmTime.tm_mday = 1;                     // Set day to 1st (default)
    return mktime(&tmTime);                 // Convert tm structure to time_t
}

Attendance::Attendance(int id) : checkOut({ 0, 0, 0 })
{
    // Constructor to initialize attendance with guard ID
    this->guardID = id;                     // Set the guard ID
    hoursWorked = 0;                        // Initialize hours worked to 0
    time_t t = time(0);                     // Get current time
    struct tm nowP;                         // tm structure to hold local time
    struct tm* now = &nowP;                 // Pointer to the tm structure
    localtime_s(now, &t);                   // Convert time_t to local time
    date = to_string(now->tm_mday) + "/" + to_string(now->tm_mon + 1) + "/" + to_string(now->tm_year + 1900);
    // Format date as DD/MM/YYYY
    checkIn = to_string(now->tm_hour) + ":" + to_string(now->tm_min) + ":" + to_string(now->tm_sec);
    // Format check-in time as HH:MM:SS
    checkOut = "-";                         // Initialize check-out time as "-"
}

Attendance::Attendance(string date, string checkIn, string checkOut, float hours, int g_id)
    : date(date), checkIn(checkIn), checkOut(checkOut), hoursWorked(hours), guardID(g_id)
{
    // Constructor to initialize attendance with provided values
}

void Attendance::setDate(string date)
{
    // Set the date for the attendance record
    this->date = date;
}

void Attendance::displayAttendance()
{
    // Display the attendance record details
    if (hoursWorked == 0)
    {
        // If hours worked is 0, exit the function
        return;
    }

    cout << "\nDate : " << date << endl;    // Display the date

    if (hoursWorked < 1.0)
    {
        // If hours worked is less than 1, display it in minutes
        double minutesWorked = hoursWorked * 60;  // Convert hours to minutes
        cout << "Minutes Worked : " << minutesWorked << " minutes" << endl;
    }
    else
    {
        // Otherwise, display it in hours
        cout << "Hours Worked : " << hoursWorked << " hours" << endl;
    }
}

float Attendance::getHoursWorked() const
{
    // Get the total hours worked
    return hoursWorked;
}

string Attendance::getAttendance()
{
    // Get a formatted string containing the attendance details
    string combined = date + "  " + to_string(hoursWorked) + " hrs";
    return combined;
}

void Attendance::setCheckIn(string time)
{
    // Set the check-in time
    checkIn = time;
}

void Attendance::setCheckOut(string time)
{
    // Set the check-out time
    checkOut = time;
}

void Attendance::setGuard(int id)
{
    // Set the guard ID
    guardID = id;
}

void Attendance::setHoursWorked(float hours)
{
    // Set the total hours worked
    hoursWorked = hours;
}

string Attendance::getCheckIn() const
{
    // Get the check-in time
    return checkIn;
}

string Attendance::getCheckOut() const
{
    // Get the check-out time
    return checkOut;
}

string Attendance::getDate() const
{
    // Get the date of attendance
    return date;
}

 int Attendance::getGuardID() const
 {
     // Get the guard ID (commented out)
     return guardID;
 }

void Attendance::saveToFile()
{
    // Save the attendance record to a file
    ofstream attFile("attendance.txt", ios::out | ios::app); // Open the file in append mode

    if (!attFile)
    {
        // If the file could not be opened, display an error message
        cerr << "Error: Could not open file Employee for writing." << endl;
        return;
    }

    // Write the attendance details to the file in the specified format
    attFile << "@" << date << "|" << checkIn << "|" << checkOut << "|" << to_string(hoursWorked) << "|" << to_string(guardID) << "|";

    attFile.close();  // Close the file
}
