#pragma once
#ifndef GUARD_H
#define GUARD_H

#include "AllWorkers.h"
#include"AttendanceInterface.h"
#include "Employee.h"
#include <string>
#include"System.h"
using namespace std;

class Employee;
class System;

class Guard :public AllWorkers {
private:
    static int count;
    int id;
    bool onDuty;
    AttendanceInterface* attendanceInterface;
public:
    // Guard();
    Guard(const string& name, const string& cnic);
    Guard(int id, string name, string cnic, bool onDuty);
    int getID() const;
    bool markCheckInTime();
    bool markCheckOutTime();
    bool isOnDuty() const;
    void setOnDutyFalse();
    void displayGuardDetails();
    bool saveDataToFile();
    void setOnDutyTrue(System* s);
};

#endif