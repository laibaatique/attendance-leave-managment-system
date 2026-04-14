#pragma once
#ifndef ATTENDANCEINTERFACE_H
#define ATTENDANCEINTERFACE_H

//#include "Leave.h"

class AttendanceInterface
{
public:
    virtual bool markCheckIn(int empID, int guardID) = 0;
    virtual bool markCheckOut(int empID) = 0;
};

#endif