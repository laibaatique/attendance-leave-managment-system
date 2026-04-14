#pragma once
#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "AllWorkers.h"

#include "LeaveApplication.h"
//#include "LeaveApprovalInterface.h"
#include "AttendanceData.h"
#include"Attendance.h"
#include"ApprovalRoleInterface.h"
#include "Notify.h"
#include "LeaveData.h"
//#include"OutstandingLeavesInterfaceSupervisor.h"


using namespace std;

class AttendanceData;
class Attendance;
class LeaveApplication;
class LeaveData;
//class OutstandingLeaves;

class Employee : public AllWorkers
{
private:
	AttendanceData* attendanceData;
	vector<LeaveApplication*> leaveApplications;
	static int count;
	static int notificationID;
	int id;
	Employee* supervisor;
	vector<Employee*> subordinates;
	vector<Notify*> notifications;
	ApprovalRoleInterface* role;
	LeaveData* leaveData;

	void loadLeaveApplications();
	void loadNotifications();
	bool checkConstraints(const string type, time_t start, time_t end);

public:
	Employee(const int id, const string& name, const string& cnic, Employee* supervisor);
	~Employee();
	Employee(const string& name, const string& cnic, Employee* supervisor);
	AttendanceData* getAttendnaceData();
	LeaveApplication* applyForLeave(const string type, const string reason, time_t start, time_t end, const string address);
	bool addSubordinate(Employee* emp);
	//void setLeaveData(LeaveData* ld);
	vector<Employee*>getSubordinates();
	void setApprovalRoleInterface(ApprovalRoleInterface* role);
	ApprovalRoleInterface* getApprovalRoleInterface();
	string viewLeaves() const;
	void viewAllLeaves() const;
	void viewPendingLeaves();
	int getID() const;
	vector<LeaveApplication*>& getAllLeaveApplications();
	Employee* getSupervisor() const;
	bool checkIfSupervisor();
	void displayAllAttendance();
	void displayRecentAttendance();
	string lowAttendanceReportContent(string month, int year, int percentage);
	string outstandingLeavesReportContent();
	string completeAttendanceReportContent();
	string recentMonthAttendanceReportContent();
	string leaveDetailsReportContent();
	void showNotifications();
	void setNotification(string message);
	LeaveData* getLeaveData();
	bool saveDataToFile();
	void loadEmployeeData();

};

#endif