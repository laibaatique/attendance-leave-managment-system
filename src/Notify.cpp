#include "Notify.h" // Include the header file for the Notify class
#include <iostream> // Include for input/output operations
#include <ctime>    // Include for time-related functionality (not used in this file)
#include <string>   // Include for string manipulation
#include <fstream>  // Include for file input/output operations
using namespace std;

Notify::Notify(int id, string message)
{
    // Constructor initializes the Notify object with an ID and a notification message
    this->id = id;
   
    notification = message;
}

void Notify::setID(int id)
{
    // Setter method to set the ID of the notification
    this->id = id;
}

void Notify::setNotification(string notification)
{
    // Setter method to set the notification message
    this->notification = notification;
}

int Notify::getID()
{
    // Getter method to retrieve the ID of the notification
    return id;
}

string Notify::getNotification()
{
    // Getter method to retrieve the notification message
    return notification;
}

void Notify::saveToFile()
{
    // Method to save the notification details to a file

    ofstream attFile("notifications.txt", ios::out | ios::app);
    // Open the file "notifications.txt" in output mode, truncating its content

    if (!attFile)
    {
        // Check if the file was opened successfully
        cerr << "Error: Could not open file Employee for writing." << endl;
        return;
    }

    // Write the notification details to the file in a specific format: @ID|Notification|
    attFile << "@" << id << "|" << notification << "|";

    attFile.close(); // Close the file to free resources
}
