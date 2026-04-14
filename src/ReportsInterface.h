#pragma once
#ifndef REPORTINTERFACE_H
#define REPORTINTERFACE_H

//#include "Employee.h"
class Report;
class Employee;
class ReportInterface
{
public:
    virtual Report* generateAttendanceReport(char option, Employee* emp) = 0;
    virtual Report* generateOutstandingLeaveReport() = 0;
    virtual Report* generateEmpLeaveReport(Employee* emp) = 0;
    virtual Report* generateLowAttendanceReport(string month, int year, int percentage) = 0;
};

#endif
