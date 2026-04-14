#pragma once
#ifndef SYSTEM_H
#define SYSTEM_H
#include "Report.h"
#include"LeaveData.h"
#include "AllWorkers.h"
#include "Employee.h"
#include "Guard.h"
#include "Director.h"
#include <vector>
#include "ReportsInterface.h"
//#include"OutstandingLeavesInterfaceDirector.h"
//#include"OutstandingLeavesInterfaceSupervisor.h"
#include"AttendanceInterface.h"
#include"ApprovalRoleInterface.h"
#include"ApprovalProcessingInterface.h"
class Director;
class Guard;

class System : public ReportInterface, public AttendanceInterface, public ApprovalRoleInterface
{
    vector<Report*> allReports;
    vector<AllWorkers*> allWorkers;
    ApprovalProcessingInterface* process = nullptr;

    void loadSubordinates();
    void loadReports();

public:
    //void showAllReports();
   // void showAllEmployees();
    //void showAllGuards();
    //void showDirector();
    void loadSystemData();
    Employee* findEmployee(int id);
    Guard* findGuard(int id);
    Director* findDirector(int id);
    bool markCheckIn(int empID, int guardID);
    bool markCheckOut(int empID);
    Report* generateAttendanceReport(char option, Employee* emp);
    Report* generateOutstandingLeaveReport();
    Report* generateEmpLeaveReport(Employee* emp);
    Report* generateLowAttendanceReport(string month, int year, int percentage);
    void saveState();
    void approveLeave(ApprovalProcessingInterface* process, int id);
    // void populateOutstandingLeaves(OutstandingLeaves* outstandingLeaves);
     //vector<LeaveApplication*> showOutStandingLeaves();
     //vector<LeaveApplication*> showOutStandingLeaves(int id);
    ~System();
};

#endif