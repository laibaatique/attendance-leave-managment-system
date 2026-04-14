#include "Leave.h"        // Include the Leave class header
#include "LeaveData.h"    // Include the LeaveData class header to manage leave balances
#include <string>         // Include string for string manipulations
#include <iostream>       // Include iostream for input/output operations

using namespace std;

// Get the current date as a string in the format "YYYY-MM-DD"
string getCurrentDate()
{
    time_t t = time(nullptr); // Get the current time
    struct tm currentDate;

    // Use localtime_s for thread safety
    if (localtime_s(&currentDate, &t) != 0)
    {
        cerr << "Failed to get local time.\n"; // Error handling if localtime_s fails
        return "";
    }

    stringstream dateStream;
    dateStream << put_time(&currentDate, "%d/%m/%Y"); // Format the date into a string
    return dateStream.str(); // Return the formatted date string
}

// Convert a string (e.g., "DD/MM/YYYY") into a time_t object
time_t stringToDate1(const string& dateStr)
{
    struct tm tm = {};      // Initialize a tm structure to zero
    stringstream ss(dateStr); // Create a stringstream to parse the date string
    char delimiter;

    // Parse the day, month, and year from the string
    ss >> tm.tm_mday >> delimiter >> tm.tm_mon >> delimiter >> tm.tm_year;

    tm.tm_mon -= 1;     // Adjust for 0-based month
    tm.tm_year -= 1900; // Adjust year to be since 1900
    tm.tm_hour = 0;     // Set the time to 00:00:00
    tm.tm_min = 0;
    tm.tm_sec = 0;

    return mktime(&tm); // Convert tm structure to time_t and return
}

// Initialize static member variable `count` for generating unique leave IDs
int Leave::count = 5;

// Leave constructor to initialize leave with a given ID, duration, and associated leave application
Leave::Leave(int id, int duration, LeaveApplication* app)
{
    leaveID = id;     // Set the leave ID
    this->duration = duration;  // Set the leave duration
    leaveApplication = app;    // Set the associated leave application
}

// Alternate constructor to generate a unique leave ID and initialize with given duration and application
Leave::Leave(int duration, LeaveApplication* application)
{
    leaveID = count; // Set the unique ID
    count++;         // Increment the static count for the next leave
    this->duration = duration;  // Set the leave duration
    leaveApplication = application;  // Set the associated leave application
}

// Destructor to clean up the leave application pointer
Leave::~Leave()
{
    leaveApplication = nullptr;  // Nullify the leave application pointer
}

// Get the unique leave ID
int Leave::getLeaveID() const
{
    return leaveID;  // Return the leave ID
}

// Casual Leave implementation
CasualLeave::CasualLeave(int duration, LeaveApplication* application) : Leave(duration, application)
{
    this->duration = duration;  // Set the duration for Casual Leave
}

// Clone the CasualLeave object (used for copying or duplication purposes)
CasualLeave* CasualLeave::clone() const
{
    return new CasualLeave(*this); // Create a new instance with the same data
}

// Get the duration of Casual Leave
int CasualLeave::getDuration()
{
    return duration; // Return the duration of Casual Leave
}

// Approve the Casual Leave application
bool CasualLeave::approveLeave()
{
    time_t startDate = stringToDate1(leaveApplication->getStartDate()); // Convert the start date string to time_t
    time_t endDate = stringToDate1(leaveApplication->getEndDate()); // Convert the end date string to time_t
    AttendanceData* attData = leaveApplication->getEmployee()->getAttendnaceData(); // Get the employee's attendance data
    double differenceInSeconds = difftime(endDate, startDate); // Calculate the difference in seconds between start and end dates

    int differenceInDays = static_cast<int>(differenceInSeconds / 86400) + 1; // Convert the difference to days

    // Update attendance for each working day within the leave period
    for (time_t currentDate = startDate; currentDate <= endDate; currentDate += 86400) // Loop through each day
    {
        struct tm timeInfo1;
        struct tm* timeInfo = &timeInfo1;
        localtime_s(timeInfo, &currentDate); // Get the local time for the current date

        // Check if the current day is a working day (Monday to Friday)
        if (timeInfo->tm_wday >= 1 && timeInfo->tm_wday <= 5)
        {
            // Format the date as "DD/MM/YYYY"
            string formattedDate = to_string(timeInfo->tm_mday) + "/" + to_string(timeInfo->tm_mon + 1) + "/" + to_string(timeInfo->tm_year + 1900);
            string empty = "-"; // Empty string for check-in and check-out times

            // Create a new Attendance object and set its details
            Attendance* newAttendance = new Attendance(0);
            newAttendance->setDate(formattedDate);
            newAttendance->setCheckIn(empty);
            newAttendance->setCheckOut(empty);
            float hrs = 8.0; // Assume 8 hours of work for each working day
            newAttendance->setHoursWorked(hrs);
            newAttendance->setGuard(0);

            // Add the new attendance record to the employee's attendance data
            attData->addAttendance(newAttendance);
        }
        else
        {
            differenceInDays--; // Reduce the leave duration if it's a non-working day
        }
    }

    // Update the employee's leave balance
    LeaveData* leaveData = leaveApplication->getEmployee()->getLeaveData();
    leaveData->updateCasualLeaves(differenceInDays);

    // Update the leave application status
    leaveApplication->setStatus("Approved");
    leaveApplication->setApprovalDate(getCurrentDate()); // Set the approval date
    if (leaveApplication->getApprovalByDirector() == true)
    {
        leaveApplication->setComments("Leave approved by Director");
    }
    else
    {
        leaveApplication->setComments("Leave approved by " + leaveApplication->getEmployee()->getSupervisor()->getName());
    }
    // leaveApplication->setLeave(nullptr); // Nullify the leave application object
     //leaveApplication = nullptr; // Nullify the leave pointer
    return true; // Return true indicating successful approval
}

// Reject the Casual Leave application
bool CasualLeave::rejectLeave()
{
    leaveApplication->setApprovalByDirector(false); // Set the approval by director to false
    leaveApplication->setStatus("Rejected"); // Set the status of the leave to "Rejected"
    leaveApplication->setComments("Leave rejected by " + leaveApplication->getEmployee()->getName()); // Add rejection comments
    leaveApplication->setLeave(nullptr); // Nullify the leave object
    leaveApplication = nullptr; // Nullify the leave pointer

    return true; // Return true indicating successful rejection
}

// Set the leave application for this leave instance
void CasualLeave::setLeaveApplication(LeaveApplication* leaveApplication)
{
    this->leaveApplication = leaveApplication; // Assign the leave application pointer
}

// Earned Leave implementation
EarnedLeave::EarnedLeave(int duration, LeaveApplication* application) : Leave(duration, application)
{
    this->duration = duration; // Set the duration for Earned Leave
}

// Clone the EarnedLeave object
EarnedLeave* EarnedLeave::clone() const
{
    return new EarnedLeave(*this); // Create a new instance with the same data
}

// Get the duration of Earned Leave
int EarnedLeave::getDuration()
{
    return duration; // Return the duration of Earned Leave
}


// Approves the earned leave application
bool EarnedLeave::approveLeave()
{
    time_t startDate = stringToDate1(leaveApplication->getStartDate()); // Convert start date string to time_t
    time_t endDate = stringToDate1(leaveApplication->getEndDate());     // Convert end date string to time_t
    AttendanceData* attData = leaveApplication->getEmployee()->getAttendnaceData(); // Get the employee's attendance data
    double differenceInSeconds = difftime(endDate, startDate); // Calculate the difference in seconds between start and end dates

    int differenceInDays = static_cast<int>(differenceInSeconds / 86400) + 1; // Convert difference to days (86400 seconds in a day)

    // Loop through each day in the leave period and update attendance data
    for (time_t currentDate = startDate; currentDate <= endDate; currentDate += 86400) // 86400 seconds per day
    {
        struct tm timeInfo1;
        struct tm* timeInfo = &timeInfo1;
        localtime_s(timeInfo, &currentDate); // Convert currentDate to tm structure
        if (timeInfo->tm_wday >= 1 && timeInfo->tm_wday <= 5) // Only consider weekdays (Monday to Friday)
        {
            // Format the date as "DD/MM/YYYY"
            string formattedDate = to_string(timeInfo->tm_mday) + "/" + to_string(timeInfo->tm_mon + 1) + "/" + to_string(timeInfo->tm_year + 1900);
            string empty = "-"; // Placeholder for check-in and check-out times
            Attendance* newAttendance = new Attendance(0); // Create a new attendance record
            newAttendance->setDate(formattedDate); // Set the date of the attendance
            newAttendance->setCheckIn(empty); // Set check-in time as empty (no check-in for leave days)
            newAttendance->setCheckOut(empty); // Set check-out time as empty
            float hrs = 8.0; // Assume 8 hours worked for each leave day
            newAttendance->setHoursWorked(hrs); // Set the hours worked
            newAttendance->setGuard(0); // Set the guard to 0 (not relevant for leave)

            // Add the new attendance record to the employee's attendance data
            attData->addAttendance(newAttendance);
        }
        else
        {
            differenceInDays--; // Subtract a day if the current date is a weekend
        }
    }

    // Update leave balances
    LeaveData* leaveData = leaveApplication->getEmployee()->getLeaveData();
    leaveData->updateEarnedLeaves(differenceInDays); // Update earned leave balance

    // Update the leave application status and comments
    leaveApplication->setStatus("Approved");
    leaveApplication->setApprovalDate(getCurrentDate()); // Set the approval date to the current date
    if (leaveApplication->getApprovalByDirector() == true)
    {
        leaveApplication->setComments("Leave approved by Director");
    }
    else
    {
        leaveApplication->setComments("Leave approved by " + leaveApplication->getEmployee()->getSupervisor()->getName());
    }
    // leaveApplication->setLeave(nullptr); // Set the leave to nullptr as it's now processed
   //  leaveApplication = nullptr; // Nullify the leave application pointer
    return true; // Return true indicating successful approval
}

// Reject the earned leave application
bool EarnedLeave::rejectLeave()
{
    // Set the status of the leave application to "Rejected" and update comments
    leaveApplication->setApprovalByDirector(false);
    leaveApplication->setStatus("Rejected");
    leaveApplication->setComments("Leave rejected by " + leaveApplication->getEmployee()->getName());
    leaveApplication->setLeave(nullptr); // Nullify the leave application
    leaveApplication = nullptr; // Nullify the leave application pointer

    return true; // Return true indicating successful rejection
}

// Set the leave application for the earned leave
void EarnedLeave::setLeaveApplication(LeaveApplication* leaveApplication)
{
    this->leaveApplication = leaveApplication; // Assign the leave application to this object
}


// OfficialLeave implementation
OfficialLeave::OfficialLeave(int duration, const string& reason, LeaveApplication* application) : Leave(duration, application)
{
    this->duration = duration;
    this->reason = reason;
}


// Approve the official leave application
bool OfficialLeave::approveLeave()
{
    time_t startDate = stringToDate1(leaveApplication->getStartDate()); // Convert start date string to time_t
    time_t endDate = stringToDate1(leaveApplication->getEndDate());     // Convert end date string to time_t
    AttendanceData* attData = leaveApplication->getEmployee()->getAttendnaceData(); // Get the employee's attendance data
    double differenceInSeconds = difftime(endDate, startDate); // Calculate the difference in seconds between start and end dates

    int differenceInDays = static_cast<int>(differenceInSeconds / 86400) + 1; // Convert the difference to days

    // Loop through each day in the leave period and update attendance data
    for (time_t currentDate = startDate; currentDate <= endDate; currentDate += 86400) // 86400 seconds per day
    {
        struct tm timeInfo1;
        struct tm* timeInfo = &timeInfo1;
        localtime_s(timeInfo, &currentDate); // Convert currentDate to tm structure
        if (timeInfo->tm_wday >= 1 && timeInfo->tm_wday <= 5) // Only consider weekdays (Monday to Friday)
        {
            // Format the date as "DD/MM/YYYY"
            string formattedDate = to_string(timeInfo->tm_mday) + "/" + to_string(timeInfo->tm_mon + 1) + "/" + to_string(timeInfo->tm_year + 1900);
            string empty = "-"; // Placeholder for check-in and check-out times
            Attendance* newAttendance = new Attendance(0); // Create a new attendance record
            newAttendance->setDate(formattedDate); // Set the date of the attendance
            newAttendance->setCheckIn(empty); // Set check-in time as empty (no check-in for leave days)
            newAttendance->setCheckOut(empty); // Set check-out time as empty
            float hrs = 8.0; // Assume 8 hours worked for each leave day
            newAttendance->setHoursWorked(hrs); // Set the hours worked
            newAttendance->setGuard(0); // Set the guard to 0 (not relevant for leave)

            // Add the new attendance record to the employee's attendance data
            attData->addAttendance(newAttendance);
        }
        else
        {
            differenceInDays--; // Subtract a day if the current date is a weekend
        }
    }

    // Update leave balances
    LeaveData* leaveData = leaveApplication->getEmployee()->getLeaveData();
    leaveData->updateOfficialLeaves(differenceInDays); // Update official leave balance

    // Update the leave application status and comments
    leaveApplication->setStatus("Approved");
    leaveApplication->setApprovalDate(getCurrentDate()); // Set the approval date to the current date
    if (leaveApplication->getApprovalByDirector() == true)
    {
        leaveApplication->setComments("Leave approved by Director");
    }
    else
    {
        leaveApplication->setComments("Leave approved by " + leaveApplication->getEmployee()->getSupervisor()->getName());
    } // Add approval comment
   // leaveApplication->setLeave(nullptr); // Set the leave to nullptr as it's now processed
   // leaveApplication = nullptr; // Nullify the leave application pointer
    return true; // Return true indicating successful approval
}

// Get the duration of the official leave
int OfficialLeave::getDuration()
{
    return duration; // Return the duration of the official leave
}

// Clone the official leave object (used for copying or duplication purposes)
OfficialLeave* OfficialLeave::clone() const
{
    return new OfficialLeave(*this); // Create a new instance with the same data
}

// Set the leave application for the official leave
void OfficialLeave::setLeaveApplication(LeaveApplication* leaveApplication)
{
    this->leaveApplication = leaveApplication; // Assign the leave application to this object
}

// Reject the official leave application
bool OfficialLeave::rejectLeave()
{
    leaveApplication->setApprovalByDirector(false); // Set the approval status to false
    leaveApplication->setStatus("Rejected"); // Set the status to "Rejected"
    leaveApplication->setComments("Leave rejected by " + leaveApplication->getEmployee()->getName()); // Add rejection comment
    leaveApplication->setLeave(nullptr); // Nullify the leave application
    leaveApplication = nullptr; // Nullify the leave application pointer

    return true; // Return true indicating successful rejection
}


// UnpaidLeave implementation
UnpaidLeave::UnpaidLeave(int duration, const string& reason, LeaveApplication* application) : Leave(duration, application)
{
    this->duration = duration;  // Set the duration for the unpaid leave
    this->reason = reason;      // Set the reason for the unpaid leave
}

// Approves the unpaid leave application
bool UnpaidLeave::approveLeave()
{
    // Convert start and end dates from string to time_t
    time_t startDate = stringToDate1(leaveApplication->getStartDate());
    time_t endDate = stringToDate1(leaveApplication->getEndDate());

    // Get the leave data of the employee
    LeaveData* leaveData = leaveApplication->getEmployee()->getLeaveData();

    int workingDays = 0; // Initialize the count of working days

    // Loop through each day in the leave period and count working days (weekdays)
    for (time_t currentDate = startDate; currentDate <= endDate; currentDate += 86400) // 86400 seconds = 1 day
    {
        struct tm timeInfo1;
        struct tm* timeInfo = &timeInfo1;
        localtime_s(timeInfo, &currentDate); // Convert currentDate to tm structure
        if (timeInfo->tm_wday >= 1 && timeInfo->tm_wday <= 5) // Only count weekdays (Monday to Friday)
        {
            workingDays++; // Increment the working days count for each weekday
        }
    }

    // Update the unpaid leave balance in the employee's leave data
    leaveData->updateUnpaidLeaves(workingDays);

    // Update the leave application status and related details
    leaveApplication->setStatus("Approved");  // Set the leave status to "Approved"
    leaveApplication->setApprovalDate(getCurrentDate()); // Set the approval date to the current date
    if (leaveApplication->getApprovalByDirector() == true)
    {
        leaveApplication->setComments("Leave approved by Director");
    }
    else
    {
        leaveApplication->setComments("Leave approved by " + leaveApplication->getEmployee()->getSupervisor()->getName());
    }
    // leaveApplication->setLeave(nullptr);  // Nullify the leave object in the application as it's now processed
     //leaveApplication = nullptr; // Nullify the leave application pointer

    return true; // Return true indicating the leave application was successfully approved
}

// Returns the duration of the unpaid leave
int UnpaidLeave::getDuration()
{
    return duration;  // Return the duration of the unpaid leave
}

// Rejects the unpaid leave application
bool UnpaidLeave::rejectLeave()
{
    // Set the approval status to false and mark the leave as "Rejected"
    leaveApplication->setApprovalByDirector(false);
    leaveApplication->setStatus("Rejected"); // Set the status of the leave to "Rejected"
    leaveApplication->setComments("Leave rejected by " + leaveApplication->getEmployee()->getName()); // Add rejection comments
    leaveApplication->setLeave(nullptr);  // Nullify the leave object in the application
    leaveApplication = nullptr; // Nullify the leave application pointer

    return true; // Return true indicating the leave application was successfully rejected
}

// Sets the leave application for this UnpaidLeave instance
void UnpaidLeave::setLeaveApplication(LeaveApplication* leaveApplication)
{
    this->leaveApplication = leaveApplication; // Assign the leave application to this object
}

// Clones the current UnpaidLeave object (used for copying or duplication purposes)
UnpaidLeave* UnpaidLeave::clone() const
{
    return new UnpaidLeave(*this); // Create a new instance with the same data as the current object
}
