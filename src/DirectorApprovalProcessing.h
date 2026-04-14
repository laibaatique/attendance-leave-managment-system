#pragma once
#ifndef DIRECTORAPPROVALPROCESSING_H
#define DIRECTORAPPROVALPROCESSING_H
#include "LeaveApplication.h"
#include "ApprovalProcessingInterface.h"
#include"LeaveApprovalInterface.h"
//#include "Leave.h"


class DirectorApprovalProcessing :public ApprovalProcessingInterface
{
	LeaveApprovalInterface* leaveApproval;
public:
	DirectorApprovalProcessing();
	~DirectorApprovalProcessing();
	bool approveLeave(vector<LeaveApplication*>matchedApplications);
};

#endif