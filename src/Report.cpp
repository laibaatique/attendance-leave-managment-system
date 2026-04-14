#include "Report.h"  // Include the header file for the Report class
#include <iostream>  // Include for input/output operations
#include <ctime>     // Include for working with time and dates
#include <string>    // Include for string manipulation
#include <fstream>   // Include for file input/output operations
using namespace std;

// Initialize the static member variable to keep track of report IDs
int Report::count = 1;

// Default constructor: Initializes a new report with auto-generated ID, current date, and empty content
Report::Report()
{
    reportID = count; // Assign a unique report ID
    count++;          // Increment the count for the next report
    content = "";     // Initialize content as an empty string

    time_t t = time(0);          // Get the current time
    struct tm now;
    localtime_s(&now, &t);       // Convert time to local time structure

    // Format the date as "day/month/year"
    date = to_string(now.tm_mday) + "/" + to_string(now.tm_mon + 1) + "/" + to_string(now.tm_year + 1900);
}

// Parameterized constructor: Initializes a report with specific ID, date, and content
Report::Report(int id, string date, string content)
{
    this->reportID = id;     // Set the report ID
    this->date = date;       // Set the report date
    this->content = content; // Set the report content
    count++;
}

// Parameterized constructor: Initializes a report with content and generates ID and date
Report::Report(string content)
{
    this->content = content; // Set the report content
    reportID = count;        // Assign a unique report ID
    count++;                 // Increment the count for the next report

    time_t t = time(0);          // Get the current time
    struct tm now;
    if (localtime_s(&now, &t) != 0) // Convert time to local time structure, handle errors if any
    {
        std::cerr << "Failed to get local time.\n"; // Print error message if time conversion fails
        date = ""; // Set the date as an empty string in case of failure
    }
    else
    {
        // Format the date as "day/month/year"
        date = to_string(now.tm_mday) + "/" + to_string(now.tm_mon + 1) + "/" + to_string(now.tm_year + 1900);
    }
}

// Method to display the details of the report on the console
void Report::displayReport()
{
    std::cout << "\nReport ID: " << reportID << std::endl;  // Print the report ID
    std::cout << "Date: " << date << std::endl;          // Print the report date
    std::cout << "Content: \n" << content << std::endl;    // Print the report content
}

// Setter method to update the content of the report
void Report::setContent(string content)
{
    this->content = content; // Update the content attribute
}

// Method to save the report details to a file
void Report::saveToFile()
{
    ofstream empFile("reports.txt", ios::out | ios::app); // Open the file in output mode, truncating its content

    if (!empFile) // Check if the file was opened successfully
    {
        cerr << "Error: Could not open file Reports for writing." << endl; // Print error message if file opening fails
        return;
    }

    // Write the report details to the file in the format: #ID|Date|Content$
    empFile << "#" << reportID << "|" << date << "|" << content << "$" << endl;

    empFile.close(); // Close the file to free resources
}
