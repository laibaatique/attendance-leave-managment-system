#pragma once
#ifndef LEAVEDATA_H
#define LEAVEDATA_H

#include "Leave.h"
#include "Report.h"

using namespace std;

class LeaveData
{
private:
    int casualLeaves;
    int earnedLeaves;
    int officialLeaves;
    int unpaidLeaves;
    //Employee* emp = nullptr;
    int empID;
public:
    LeaveData(int id);
    LeaveData(int c_leaves, int e_leaves, int o_leaves, int u_leaves, int empID);
    void updateCasualLeaves(int leaves);
    void updateEarnedLeaves(int leaves);
    void updateOfficialLeaves(int leaves);
    void updateUnpaidLeaves(int leaves);
    //void updateLeaves(string type);
    //LeaveData getLeaveData() const;
    int calculateCasualLeaveBalance() const;
    int calculateEarnedLeaveBalance() const;
    //Report generateEmpLeaveReport() const;
    int getCasualLeaves() const;
    int getEarnedLeaves() const;
    int getOfficialLeaves() const;
    int getUnpaidLeaves() const;
    void setLeaves(int casual, int earned, int official, int unpaid);
};

#endif