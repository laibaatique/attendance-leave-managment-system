#pragma once
#ifndef APPROVALROLEINTERFACE_H
#define APPROVALROLEINTERFACE_H

//#include "Leave.h"
#include"ApprovalProcessingInterface.h"

class ApprovalRoleInterface
{
public:
	virtual void approveLeave(ApprovalProcessingInterface* process, int id) = 0;
};

#endif