#pragma once
#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <ctime>
#include <string>
#include "Guard.h"
using namespace std;

class Guard;

class Attendance
{
private:
    string checkIn;
    string checkOut;
    float hoursWorked;
    string date;
    // Guard *guard;
    int guardID;

public:
    Attendance(int id);
    Attendance(string date, string checkIn, string checkOut, float hoursWorked, int g_id);
    // Attendance(time_t checkIn);
    float getHoursWorked() const;
    void setCheckIn(string time);
    void setCheckOut(string time);
    string getCheckIn() const;
    string getCheckOut() const;
    string getDate() const;
    void setDate(string date);
    void setHoursWorked(float hours);
    void setGuard(int id);
    void displayAttendance();
    string getAttendance();
    void saveToFile();
    int getGuardID() const;
};
#endif