#pragma once
#ifndef APPROVALPROCESSINGINTERFACE_H
#define APPROVALPROCESSINGINTERFACE_H
//#include "LeaveApplication.h"
#include<vector>
//#include "Leave.h"
class LeaveApplication;

class ApprovalProcessingInterface
{
public:
	virtual bool approveLeave(vector<LeaveApplication*>matchedApplications) = 0;
};

#endif