#pragma once
#ifndef DIRECTOR_H
#define DIRECTOR_H

#include "AllWorkers.h"
#include "Leave.h"
#include "ReportsInterface.h"
//#include "LeaveApprovalInterface.h"
//#include"OutstandingLeavesInterfaceDirector.h"
#include "System.h"
#include"ApprovalRoleInterface.h"

class System;

class Director : public AllWorkers
{
    int id;
    ReportInterface* report;
    ApprovalRoleInterface* role;
    //  OutstandingLeaves* pendingLeaves;
     // LeaveApprovalInterface* leaveApproval;
      //OutstandingLeavesInterfaceDirector* outstandingLeavesInterface;

public:
    Director();
    ~Director();
    //Director(int id, string name, string cnic);
    Director(int id, const string& name, const string& cnic, ReportInterface* report, ApprovalRoleInterface* role);
    int getID() const;

    /* void setReportInterface(ReportInterface* r);
      void setLeaveApprovalInterface(LeaveApprovalInterface* l);*/
      // void reviewPendingLeaves();

       //bool approveLeave();
       //bool rejectLeave();
    void displayDirectorDetails();
    void viewPendingLeaves();
    bool saveDataToFile();
};

#endif