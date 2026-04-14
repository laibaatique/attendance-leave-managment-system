#pragma once
#ifndef LEAVE_APPLICATION_H
#define LEAVE_APPLICATION_H

#include <string>
#include <ctime>
#include "Leave.h"
#include "Employee.h"
using namespace std;

class Leave;
class Employee;

class LeaveApplication
{
private:
    int applicationID;
    string applicationDate;
    string approvalDate;
    string status;
    string type;
    string address;
    string reason;
    string leaveStart;
    string leaveEnd;
    string comments;
    Leave* leave = nullptr;
    static int count;
    bool approvalByDirector;
    Employee* emp = nullptr;

    //int getApplicationID() const;
    //string getComments();

public:
    LeaveApplication(int id, string app_date, string approval_date, string status, string type, string address, string reason, string leaveStart, string leaveEnd, string comments, bool approvalByDirector, Employee* emp);
    LeaveApplication(const string& type, const string& reason, time_t start, time_t end, const string& address, Employee* emp);
    LeaveApplication(const LeaveApplication& other);
    ~LeaveApplication();
    string getStatus() const;
    string getStartDate() const;
    string getEndDate() const;
    string getType() const;
    string getReason();
    int getEmployeeID();
    void setStatus(const string& newStatus);
    void setApprovalDate(string date);
    void setComments(string comments);
    void displayApplicationDetails();
    string getApplicationDetails();
    void setApprovalByDirector(bool b1);
    bool getApprovalByDirector();
    Leave* getLeave();
    Employee* getEmployee();
    void setLeave(Leave* l1);
    void saveToFile();
};

#endif