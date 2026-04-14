#pragma once
#ifndef ATTENDANCE_DATA_H
#define ATTENDANCE_DATA_H

#include "Attendance.h"
#include "Report.h"
#include <vector>

class Attendance;

class AttendanceData
{
private:
    vector<Attendance*> attendanceRecords;
    // Employee* emp = nullptr;
    int empID;

public:
    AttendanceData(int id);
    AttendanceData(const AttendanceData& other);
    void addAttendance(Attendance* attendance);
    bool markCheckout();
    vector<Attendance*> getAttendanceRecords();
    bool markCheckIn(int guardID);
    float calculateHoursWorkedInMonth();
    float calculateHoursWorkedInGivenMonth(string month, int year);
    void displayMonthlyAttendance();
    void displayAllAttendance();
    string getRecentMonthAttendance();
    string getOutstandingLeaves();
    string getCompleteAttendance();
    void saveToFile();
    // ~AttendanceData();
    void loadAttendanceData();
    ~AttendanceData();

};

#endif