#pragma once
#ifndef LEAVEAPPROVALINTERFACE_H
#define LEAVEAPPROVALINTERFACE_H


class LeaveApprovalInterface
{
public:
    virtual bool approveLeave() = 0;
    virtual bool rejectLeave() = 0;
};

#endif