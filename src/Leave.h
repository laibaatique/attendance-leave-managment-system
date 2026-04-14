#pragma once
#ifndef LEAVE_H
#define LEAVE_H

#include "LeaveApprovalInterface.h"
#include "LeaveApplication.h"
#include <string>
#include <vector>
#include <ctime>
#include <sstream>
#include <iomanip>
using namespace std;

class LeaveApplication;


class Leave
{
    static int count;
    int leaveID;
    // LeaveApplication *leaveApplication;
    // int duration;
protected:
    LeaveApplication* leaveApplication;
    int duration;

public:
    Leave(const Leave& other) = default;
    ~Leave();
    Leave(int id, int duration, LeaveApplication* app);
    Leave(int duration, LeaveApplication* application);
    //virtual ~Leave() = default;
    virtual bool approveLeave() = 0;
    virtual bool rejectLeave() = 0;
    virtual int getDuration() = 0;
    int getLeaveID() const;
    virtual void setLeaveApplication(LeaveApplication* LeaveApplication) = 0;
    virtual Leave* clone() const = 0; // for copy constructor
};

class CasualLeave : public Leave, public LeaveApprovalInterface
{
private:
    // int duration;
    // LeaveApplication *leaveApplication;
    static const int ANNUAL_MAX_CASUAL = 15;
    static const int CONSECUTIVE_MAX = 4;

public:
    CasualLeave(int duration, LeaveApplication* application);
    // bool checkConstraints();
    bool approveLeave() override;
    bool rejectLeave() override;
    int getDuration() override;
    void setLeaveApplication(LeaveApplication* LeaveApplication) override;
    CasualLeave* clone() const override;
};

class EarnedLeave : public Leave, public LeaveApprovalInterface
{
private:
    // int duration;
    static const int ANNUAL_MAX_EARNED = 21;

public:
    EarnedLeave(int duration, LeaveApplication* application);
    // bool checkConstraints();
    bool approveLeave() override;
    bool rejectLeave() override;
    int getDuration() override;
    void setLeaveApplication(LeaveApplication* LeaveApplication) override;
    EarnedLeave* clone() const override;
};

class OfficialLeave : public Leave, public LeaveApprovalInterface
{
private:
    // int duration;
    string reason;

public:
    OfficialLeave(int duration, const string& reason, LeaveApplication* application);
    bool approveLeave() override;
    bool rejectLeave() override;
    int getDuration() override;
    void setLeaveApplication(LeaveApplication* LeaveApplication) override;
    OfficialLeave* clone() const override;
};

class UnpaidLeave : public Leave, public LeaveApprovalInterface
{
private:
    // int duration;
    string reason;

public:
    UnpaidLeave(int duration, const string& reason, LeaveApplication* application);
    bool approveLeave() override;
    bool rejectLeave() override;
    int getDuration() override;
    void setLeaveApplication(LeaveApplication* LeaveApplication) override;
    UnpaidLeave* clone() const override;
};

#endif