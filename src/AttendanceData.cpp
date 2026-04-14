#include "AttendanceData.h"
#include "Report.h"
#include "Attendance.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include<string>

using namespace std;

time_t stringToDate(const string& dateStr)
{
    struct tm tm = {};
    stringstream ss(dateStr);
    char delimiter;

    ss >> tm.tm_mday >> delimiter >> tm.tm_mon >> delimiter >> tm.tm_year;

    tm.tm_mon -= 1;     // Months are 0-based
    tm.tm_year -= 1900; // Years since 1900
    tm.tm_hour = 0;     // Set hours to 00:00:00
    tm.tm_min = 0;
    tm.tm_sec = 0;

    return mktime(&tm); // Convert tm to time_t
}

int monthToInt(const string& month)
{

    string lowerMonth = month;
    transform(lowerMonth.begin(), lowerMonth.end(), lowerMonth.begin(), ::tolower);

    if (lowerMonth == "january")
        return 1;
    else if (lowerMonth == "february")
        return 2;
    else if (lowerMonth == "march")
        return 3;
    else if (lowerMonth == "april")
        return 4;
    else if (lowerMonth == "may")
        return 5;
    else if (lowerMonth == "june")
        return 6;
    else if (lowerMonth == "july")
        return 7;
    else if (lowerMonth == "august")
        return 8;
    else if (lowerMonth == "september")
        return 9;
    else if (lowerMonth == "october")
        return 10;
    else if (lowerMonth == "november")
        return 11;
    else if (lowerMonth == "december")
        return 12;
    else if (lowerMonth >= "1" && lowerMonth <= "12")
        return stoi(lowerMonth);

    return -1;
}

AttendanceData::AttendanceData(int id)
{
    this->empID = id;
}
AttendanceData::AttendanceData(const AttendanceData& other)
{

    attendanceRecords = other.attendanceRecords;

    this->empID = other.empID;
}

AttendanceData::~AttendanceData()
{
    for (auto& attendance : attendanceRecords) {
        delete attendance;
    }

    attendanceRecords.clear();
}

float AttendanceData::calculateHoursWorkedInGivenMonth(string month, int year)
{
    float totalHoursWorked = 0.0f;

    int mon = monthToInt(month);
    for (auto* attendance : attendanceRecords)
    {
        time_t attendanceDate = stringToDate(attendance->getDate());
        struct tm attendanceTm;

        // Use localtime_s instead of localtime
        if (localtime_s(&attendanceTm, &attendanceDate) == 0)
        {
            int attendanceMonth = attendanceTm.tm_mon + 1;    // Month is 0-based
            int attendanceYear = attendanceTm.tm_year + 1900; // Year is 1900-based

            if (attendanceMonth == mon && attendanceYear == year)
            {
                totalHoursWorked += attendance->getHoursWorked();
            }
        }
        else
        {
            // Handle the error if localtime_s fails
            std::cerr << "Failed to convert time using localtime_s.\n";
        }
    }

    return totalHoursWorked;
}


//string AttendanceData::getOutstandingLeaves()
//{
//    string content = "";
//    vector<Attendance*> sortedRecords = attendanceRecords;
//
//    sort(sortedRecords.begin(), sortedRecords.end(), [](Attendance* a, Attendance* b)
//        { return stringToDate(a->getDate()) < stringToDate(b->getDate()); });
//
//    int consecutiveLeaves = 0;
//    string firstLeaveDate = "";
//
//    for (size_t i = 1; i < sortedRecords.size(); ++i)
//    {
//        time_t prevDate = stringToDate(sortedRecords[i - 1]->getDate());
//        time_t nextDate = stringToDate(sortedRecords[i]->getDate());
//        consecutiveLeaves = 0;
//        firstLeaveDate = "";
//        for (time_t currentDate = prevDate + 86400; currentDate < nextDate; currentDate += 86400)
//        {
//            struct tm timeInfo1;
//            struct tm* timeInfo = &timeInfo1;
//
//            // Use localtime_s instead of localtime
//            if (localtime_s(timeInfo, &currentDate) == 0)
//            {
//
//                // Check if it's a working day (Monday to Friday)
//                if (timeInfo->tm_wday >= 1 && timeInfo->tm_wday <= 5)
//                {
//                    string date = to_string(timeInfo->tm_mday) + "/" + to_string(timeInfo->tm_mon + 1) + "/" + to_string(timeInfo->tm_year + 1900);
//                    content += date + "    ";
//
//                    if (consecutiveLeaves == 0)
//                    {
//                        firstLeaveDate = date;
//                    }
//
//                    consecutiveLeaves++;
//
//                    if (consecutiveLeaves == 4)
//                    {
//                        // string notification = "Warning: 4 consecutive casual leaves detected from " + firstLeaveDate + " to " + date;
//                         //emp->setNotification(notification);
//                        consecutiveLeaves = 0;
//                        firstLeaveDate = "";
//                    }
//                }
//            }
//        }
//    }
//
//    return content;
//}

string AttendanceData::getOutstandingLeaves()
{
    string content = "";
    vector<Attendance*> sortedRecords = attendanceRecords;

    sort(sortedRecords.begin(), sortedRecords.end(), [](Attendance* a, Attendance* b)
        { return stringToDate(a->getDate()) < stringToDate(b->getDate()); });

    int consecutiveLeaves = 0;
    string firstLeaveDate = "";
    // Get the current system time
    time_t now = time(nullptr);

    for (size_t i = 1; i < sortedRecords.size(); ++i)
    {
        time_t prevDate = stringToDate(sortedRecords[i - 1]->getDate());
        time_t nextDate = stringToDate(sortedRecords[i]->getDate());
        consecutiveLeaves = 0;
        firstLeaveDate = "";
        for (time_t currentDate = prevDate + 86400; currentDate < nextDate; currentDate += 86400)
        {
            // Check if currentDate is in the past
            if (currentDate < now)
            {
                struct tm timeInfo1;
                struct tm* timeInfo = &timeInfo1;

                // Use localtime_s instead of localtime
                if (localtime_s(timeInfo, &currentDate) == 0)
                {

                    // Check if it's a working day (Monday to Friday)
                    if (timeInfo->tm_wday >= 1 && timeInfo->tm_wday <= 5)
                    {
                        string date = to_string(timeInfo->tm_mday) + "/" + to_string(timeInfo->tm_mon + 1) + "/" + to_string(timeInfo->tm_year + 1900);
                        content += date + "    ";

                        if (consecutiveLeaves == 0)
                        {
                            firstLeaveDate = date;
                        }

                        consecutiveLeaves++;

                        if (consecutiveLeaves == 4)
                        {
                            // string notification = "Warning: 4 consecutive casual leaves detected from " + firstLeaveDate + " to " + date;
                             //emp->setNotification(notification);
                            consecutiveLeaves = 0;
                            firstLeaveDate = "";
                        }
                    }

                }

            }
        }
    }

    return content;
}

string AttendanceData::getCompleteAttendance()
{
    string combined = "";
    for (auto* attendance : attendanceRecords)
    {
        combined += attendance->getAttendance() + "\n";
    }

    return combined;
}

float AttendanceData::calculateHoursWorkedInMonth()
{
    float totalHoursWorked = 0.0f;
    time_t currentTime = time(0); // Get the current time
    struct tm currentDate;

    // Use localtime_s for the current time
    if (localtime_s(&currentDate, &currentTime) != 0)
    {
        cerr << "Failed to get local time for the current time.\n";
        return 0.0f;
    }

    int currentMonth = currentDate.tm_mon + 1;    // tm_mon is 0-based, so add 1
    int currentYear = currentDate.tm_year + 1900; // tm_year is years since 1900

    for (auto* attendance : attendanceRecords)
    {
        time_t attendanceDate = stringToDate(attendance->getDate());
        struct tm attendanceTm;

        // Use localtime_s for attendance date
        if (localtime_s(&attendanceTm, &attendanceDate) == 0)
        {
            int attendanceMonth = attendanceTm.tm_mon + 1;    // Month is 0-based
            int attendanceYear = attendanceTm.tm_year + 1900; // Year is 1900-based

            if (attendanceMonth == currentMonth && attendanceYear == currentYear)
            {
                totalHoursWorked += attendance->getHoursWorked();
            }
        }
        else
        {
            // Handle error if localtime_s fails
            cerr << "Failed to convert attendance date using localtime_s.\n";
        }
    }

    return totalHoursWorked;
}



void AttendanceData::displayAllAttendance()
{
    if (attendanceRecords.size() == 0)
    {
        cout << endl << "No Attendance" << endl;
        return;
    }
    for (auto* attendnace : attendanceRecords)
    {
        attendnace->displayAttendance();
    }
}
//
void AttendanceData::displayMonthlyAttendance()
{
    time_t currentTime = time(0); // Get the current time
    struct tm currentDate;

    // Use localtime_s for current time
    if (localtime_s(&currentDate, &currentTime) != 0)
    {
        cerr << "Failed to get local time for the current date.\n";
        return;
    }

    int currentMonth = currentDate.tm_mon + 1;    // tm_mon is 0-based, so add 1
    int currentYear = currentDate.tm_year + 1900; // tm_year is years since 1900

    for (auto* attendance : attendanceRecords)
    {
        time_t attendanceDate = stringToDate(attendance->getDate());
        struct tm attendanceTm;

        // Use localtime_s for attendance date
        if (localtime_s(&attendanceTm, &attendanceDate) == 0)
        {
            int attendanceMonth = attendanceTm.tm_mon + 1;    // Month is 0-based
            int attendanceYear = attendanceTm.tm_year + 1900; // Year is 1900-based

            if (attendanceMonth == currentMonth && attendanceYear == currentYear)
            {
                attendance->displayAttendance();
            }
        }
        else
        {
            // Handle error if localtime_s fails
            cerr << "Failed to convert attendance date using localtime_s.\n";
        }
    }
}



string AttendanceData::getRecentMonthAttendance()
{
    string combined = "";
    time_t currentTime = time(0); // Get the current time
    struct tm currentDate;

    // Use localtime_s for current time
    if (localtime_s(&currentDate, &currentTime) != 0)
    {
        cerr << "Failed to get local time for the current date.\n";
        return combined;
    }

    int currentMonth = currentDate.tm_mon + 1;    // tm_mon is 0-based, so add 1
    int currentYear = currentDate.tm_year + 1900; // tm_year is years since 1900

    for (auto* attendance : attendanceRecords)
    {
        time_t attendanceDate = stringToDate(attendance->getDate());
        struct tm attendanceTm;

        // Use localtime_s for attendance date
        if (localtime_s(&attendanceTm, &attendanceDate) == 0)
        {
            int attendanceMonth = attendanceTm.tm_mon + 1;    // Month is 0-based
            int attendanceYear = attendanceTm.tm_year + 1900; // Year is 1900-based

            if (attendanceMonth == currentMonth && attendanceYear == currentYear)
            {
                combined += attendance->getAttendance() + "\n";
            }
        }
        else
        {
            // Handle error if localtime_s fails
            cerr << "Failed to convert attendance date using localtime_s.\n";
        }
    }

    return combined;
}

bool AttendanceData::markCheckout()
{
    if (attendanceRecords.empty()) // Ensure there is at least one attendance record
    {
        cerr << "No attendance records found. Cannot mark check-out.\n";
        return false;
    }

    //Attendance* lastAttendance = attendanceRecords.back(); // Get the last attendance record

    //if (lastAttendance->getCheckOut()!="-") // Check if check-out is already marked
    //{
    //    cerr << "Check-out already marked for the last attendance on " << lastAttendance->getDate() << ".\n";
    //    return false;
    //}

    time_t t = time(0); // Get the current time
    struct tm now;

    // Use localtime_s for thread safety
    if (localtime_s(&now, &t) != 0)
    {
        cerr << "Failed to get local time.\n";
        return false;
    }

    string currentDate = to_string(now.tm_mday) + "/" + to_string(now.tm_mon + 1) + "/" + to_string(now.tm_year + 1900);
    Attendance* lastAttendance = nullptr;
    for (auto it = attendanceRecords.rbegin(); it != attendanceRecords.rend(); ++it)
    {
        if ((*it)->getDate() == currentDate)
        {
            lastAttendance = *it;
            break; // Stop once we find the record for today's date
        }
    }

    // If no record with today's date is found
    if (!lastAttendance)
    {
        cerr << "No attendance record found for today's date (" << currentDate << ").\n";
        return false;
    }

    // Check if check-out is already marked
    if (lastAttendance->getCheckOut() != "-")
    {
        cerr << "Check-out already marked for the attendance on " << lastAttendance->getDate() << ".\n";
        return false;
    }

    string checkOut = to_string(now.tm_hour) + ":" + to_string(now.tm_min) + ":" + to_string(now.tm_sec);
    lastAttendance->setCheckOut(checkOut);

    // Parse check-in time
    struct tm checkInTime = {};
    if (sscanf_s(lastAttendance->getCheckIn().c_str(), "%d:%d:%d",
        &checkInTime.tm_hour, &checkInTime.tm_min, &checkInTime.tm_sec) != 3)
    {
        cerr << "Failed to parse check-in time.\n";
        return false;
    }


    // Parse check-out time
    struct tm checkOutTime = {};
    if (sscanf_s(checkOut.c_str(), "%d:%d:%d",
        &checkOutTime.tm_hour, &checkOutTime.tm_min, &checkOutTime.tm_sec) != 3)
    {
        cerr << "Failed to parse check-out time.\n";
        return false;
    }


    // Set the date to today for both times
    checkInTime.tm_year = now.tm_year;
    checkInTime.tm_mon = now.tm_mon;
    checkInTime.tm_mday = now.tm_mday;

    checkOutTime.tm_year = now.tm_year;
    checkOutTime.tm_mon = now.tm_mon;
    checkOutTime.tm_mday = now.tm_mday;

    // Convert to time_t
    time_t checkIn = mktime(&checkInTime);
    time_t checkOutTimestamp = mktime(&checkOutTime);

    if (checkIn == -1 || checkOutTimestamp == -1)
    {
        cerr << "Failed to calculate time difference.\n";
        return false;
    }

    // Calculate hours worked
    double hoursWorked = difftime(checkOutTimestamp, checkIn) / 3600.0;
    lastAttendance->setHoursWorked(static_cast<float>(hoursWorked));

    // Display hours worked
    cout << "Check-out successfully marked for " << lastAttendance->getDate() << ". ";
    if (hoursWorked < 1.0)
    {
        // Convert hoursWorked to minutes
        double minutesWorked = hoursWorked * 60;
        cout << "Minutes worked: " << minutesWorked << " minutes.\n";
    }
    else
    {
        cout << "Hours worked: " << hoursWorked << " hours.\n";
    }

    return true;
}


//bool AttendanceData::markCheckout()
//{
//    if (attendanceRecords.empty()) // Ensure there is at least one attendance record
//    {
//        cerr << "No attendance records found. Cannot mark check-out.\n";
//        return false;
//    }
//
//    Attendance* lastAttendance = attendanceRecords.back(); // Get the last attendance record
//
//    if (lastAttendance->getCheckOut() != "-") // Check if check-out is already marked
//    {
//        cerr << "Check-out already marked for the last attendance on " << lastAttendance->getDate() << ".\n";
//        return false;
//    }
//
//    time_t t = time(0); // Get the current time
//    struct tm now;
//
//    // Use localtime_s for thread safety
//    if (localtime_s(&now, &t) != 0)
//    {
//        cerr << "Failed to get local time.\n";
//        return false;
//    }
//
//
//    string checkOut = to_string(now.tm_hour) + ":" + to_string(now.tm_min) + ":" + to_string(now.tm_sec);
//    lastAttendance->setCheckOut(checkOut);
//
//    // Parse check-in time
//    struct tm checkInTime = {};
//    if (sscanf_s(lastAttendance->getCheckIn().c_str(), "%d:%d:%d",
//        &checkInTime.tm_hour, &checkInTime.tm_min, &checkInTime.tm_sec) != 3)
//    {
//        cerr << "Failed to parse check-in time.\n";
//        return false;
//    }
//
//
//    // Parse check-out time
//    struct tm checkOutTime = {};
//    if (sscanf_s(checkOut.c_str(), "%d:%d:%d",
//        &checkOutTime.tm_hour, &checkOutTime.tm_min, &checkOutTime.tm_sec) != 3)
//    {
//        cerr << "Failed to parse check-out time.\n";
//        return false;
//    }
//
//
//    // Set the date to today for both times
//    checkInTime.tm_year = now.tm_year;
//    checkInTime.tm_mon = now.tm_mon;
//    checkInTime.tm_mday = now.tm_mday;
//
//    checkOutTime.tm_year = now.tm_year;
//    checkOutTime.tm_mon = now.tm_mon;
//    checkOutTime.tm_mday = now.tm_mday;
//
//    // Convert to time_t
//    time_t checkIn = mktime(&checkInTime);
//    time_t checkOutTimestamp = mktime(&checkOutTime);
//
//    if (checkIn == -1 || checkOutTimestamp == -1)
//    {
//        cerr << "Failed to calculate time difference.\n";
//        return false;
//    }
//
//    // Calculate hours worked
//    double hoursWorked = difftime(checkOutTimestamp, checkIn) / 3600.0;
//    lastAttendance->setHoursWorked(static_cast<float>(hoursWorked));
//
//    // Display hours worked
//    cout << "Check-out successfully marked for " << lastAttendance->getDate() << ". ";
//    if (hoursWorked < 1.0)
//    {
//        // Convert hoursWorked to minutes
//        double minutesWorked = hoursWorked * 60;
//        cout << "Minutes worked: " << minutesWorked << " minutes.\n";
//    }
//    else
//    {
//        cout << "Hours worked: " << hoursWorked << " hours.\n";
//    }
//
//    return true;
//}



void AttendanceData::addAttendance(Attendance* attendance)
{
    attendanceRecords.push_back(attendance);
}

void AttendanceData::saveToFile()
{

    ofstream attFile("attendance.txt", ios::out | ios::app);

    if (!attFile)
    {
        cerr << "Error: Could not open file Attendance for writing." << endl;
        return;
    }
    attFile.close();
    if (attendanceRecords.size() != 0)
    {
        ofstream attFile("attendance.txt", ios::out | ios::app);
        attFile << "#";
        attFile << to_string(empID);
        attFile.close();
        for (auto attend : attendanceRecords)
        {

            attend->saveToFile();
        }
        ofstream attFile1("attendance.txt", ios::out | ios::app);
        attFile1 << "$" << endl;
        attFile1.close();
    }
}


void AttendanceData::loadAttendanceData()
{
    std::ifstream attFile("attendance.txt");
    if (!attFile)
    {
        cerr << "Error: Could not open Attendance file for reading." << endl;
        return;
    }

    string line;

    while (getline(attFile, line)) {

        size_t startPos = line.find('#') + 1;
        size_t idEndPos = line.find('@', startPos);
        int id = stoi(line.substr(startPos, idEndPos - startPos));

        if (id == empID) {
            size_t recordStartPos = idEndPos + 1; //for first '@'
            while (recordStartPos < line.size()) {
                size_t nextRecordPos = line.find('@', recordStartPos);
                if (nextRecordPos == string::npos) //this means that '@' is not found
                {
                    nextRecordPos = line.find('$', recordStartPos); // end of line
                }

                string attendanceRecord = line.substr(recordStartPos, nextRecordPos - recordStartPos);


                size_t datePos = attendanceRecord.find('|');
                size_t checkInPos = attendanceRecord.find('|', datePos + 1);
                size_t checkOutPos = attendanceRecord.find('|', checkInPos + 1);
                size_t hoursPos = attendanceRecord.find('|', checkOutPos + 1);
                size_t guardIdPos = attendanceRecord.find('|', checkOutPos + 1);

                string date = attendanceRecord.substr(0, datePos);
                string checkIn = attendanceRecord.substr(datePos + 1, checkInPos - datePos - 1);
                string checkOut = attendanceRecord.substr(checkInPos + 1, checkOutPos - checkInPos - 1);
                float hours = stof(attendanceRecord.substr(checkOutPos + 1, hoursPos - checkOutPos - 1));
                int guardID = std::stoi(attendanceRecord.substr(hoursPos + 1, guardIdPos - hoursPos - 1));


                Attendance* att = new Attendance(date, checkIn, checkOut, hours, guardID);


                addAttendance(att);


                recordStartPos = nextRecordPos + 1;
            }
        }
    }
    attFile.close();
}

vector<Attendance*> AttendanceData::getAttendanceRecords()
{
    return attendanceRecords;
}


// Marks the check-in time for an Employee (if the Guard is on duty)
//bool AttendanceData::markCheckIn(int guardID)
//{
//    // Get the current date
//    time_t t = time(0);
//    struct tm nowP;
//    struct tm* now = &nowP;     // Pointer to the tm structure
//    localtime_s(now, &t);
//    string currentDate = to_string(now->tm_mday) + "/" + to_string(now->tm_mon + 1) + "/" + to_string(now->tm_year + 1900);
//
//    if (!attendanceRecords.empty()) // Ensure there are attendance records
//    {
//        Attendance* lastRecord = attendanceRecords.back(); // Get the last attendance record
//        if (lastRecord->getDate() == currentDate) // Check if it's today's date
//        {
//            cerr << "Attendance for " << currentDate << " already exists for employee ID: " << empID << endl;
//            return false; // Attendance for the same day already exists
//        }
//    }
//
//    // Create a new Attendance object and set the Guard's ID for check-in
//    Attendance* newAttendance = new Attendance(guardID);
//
//    // Add the new attendance record to the Employee's attendance data
//    addAttendance(newAttendance);
//    cout << "\nThe employee is marked in successfully";
//    return true; // Return true to indicate successful check-in
//}


// Marks the check-in time for an Employee (if the Guard is on duty)
bool AttendanceData::markCheckIn(int guardID)
{
    // Get the current date
    time_t t = time(0);
    struct tm nowP;
    struct tm* now = &nowP;     // Pointer to the tm structure
    localtime_s(now, &t);
    string currentDate = to_string(now->tm_mday) + "/" + to_string(now->tm_mon + 1) + "/" + to_string(now->tm_year + 1900);

    // Check attendance records from the end to find the first record with a non-zero guard ID

    if (!attendanceRecords.empty()) // Ensure there are attendance records
    {
        // Check attendance records from the end to find the first record with a non-zero guard ID
        for (auto it = attendanceRecords.rbegin(); it != attendanceRecords.rend(); ++it)
        {
            if ((*it)->getGuardID() != 0) // Assuming getGuardID() exists in the Attendance class
            {
                if ((*it)->getDate() == currentDate) // Check if it's today's date
                {
                    cerr << "Attendance already marked for " << currentDate << "." << endl;
                    return false; // Guard is already marked in for today
                }
                break; // Stop checking further once a non-zero guard ID is found
            }
        }
    }

    // Create a new Attendance object and set the Guard's ID for check-in
    Attendance* newAttendance = new Attendance(guardID);

    // Add the new attendance record to the Employee's attendance data
    addAttendance(newAttendance);
    cout << "\nThe employee is marked in successfully";
    return true; // Return true to indicate successful check-in
}
