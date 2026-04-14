#pragma once
#ifndef SUPERVISORAPPROVALPROCESSING_H
#define SUPERVISORAPPROVALPROCESSING_H
#include "LeaveApplication.h"
#include "ApprovalProcessingInterface.h"
#include"LeaveApprovalInterface.h"
//#include "Leave.h"


class SupervisorApprovalProcessing :public ApprovalProcessingInterface
{
	LeaveApprovalInterface* leaveApproval;
public:
	SupervisorApprovalProcessing();
	~SupervisorApprovalProcessing();
	bool approveLeave(vector<LeaveApplication*>matchedApplications);
};

#endif