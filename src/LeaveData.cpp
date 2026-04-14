#include "LeaveData.h"  // Include the LeaveData class header to manage leave balances
//#include "Leave.h"      // Include the Leave class header for leave-related operations
#include "Report.h"     // Include the Report class header to generate leave reports


using namespace std;

// Default constructor initializes all leave balances to 0
LeaveData::LeaveData(int id)
    : casualLeaves(0), // Starting balance for casual leaves
    earnedLeaves(0),   // Starting balance for earned leaves
    officialLeaves(0), // Starting balance for official leaves
    unpaidLeaves(0)    // Starting balance for unpaid leaves
{
    this->empID = id;
}


// Parameterized constructor to initialize leave balances with provided values
LeaveData::LeaveData(int c_leaves, int e_leaves, int o_leaves, int u_leaves, int empID)
{
    casualLeaves = c_leaves;   // Set casual leaves balance
    earnedLeaves = e_leaves;   // Set earned leaves balance
    officialLeaves = o_leaves; // Set official leaves balance
    unpaidLeaves = u_leaves;   // Set unpaid leaves balance
    this->empID = empID;
}

// Update the leave balance based on the type of leave
//void LeaveData::updateLeaves(string type)
//{
//    // Check the type of leave and update the corresponding balance
//    if (type == "casual" || type == "Casual")
//    {
//        casualLeaves++; // Increment casual leave balance
//    }
//    else if (type == "earned" || type == "Earned")
//    {
//        earnedLeaves++; // Increment earned leave balance
//    }
//    else if (type == "official" || type == "Official")
//    {
//        officialLeaves++; // Increment official leave balance
//    }
//    else if (type == "unpaid" || type == "Unpaid")
//    {
//        unpaidLeaves++; // Increment unpaid leave balance
//    }
//}

// Update the balance for casual leaves
void LeaveData::updateCasualLeaves(int leaves)
{
    casualLeaves += leaves; // Increment casual leave balance by the given number of leaves
}

// Update the balance for earned leaves
void LeaveData::updateEarnedLeaves(int leaves)
{
    earnedLeaves += leaves; // Increment earned leave balance by the given number of leaves
}

// Update the balance for official leaves
void LeaveData::updateOfficialLeaves(int leaves)
{
    officialLeaves += leaves; // Increment official leave balance by the given number of leaves
}

// Update the balance for unpaid leaves
void LeaveData::updateUnpaidLeaves(int leaves)
{
    unpaidLeaves += leaves; // Increment unpaid leave balance by the given number of leaves
}

// Returns the current leave data object (for making copies of the data)
//LeaveData LeaveData::getLeaveData() const
//{
//    return *this; // Return a copy of the current LeaveData object
//}

// Calculate the remaining balance of casual leaves (assuming a max of 15 casual leaves)
int LeaveData::calculateCasualLeaveBalance() const
{
    return 15 - casualLeaves; // Return the remaining casual leaves
}

// Calculate the remaining balance of earned leaves (assuming a max of 21 earned leaves)
int LeaveData::calculateEarnedLeaveBalance() const
{
    return 21 - earnedLeaves; // Return the remaining earned leaves
}

// Generates a leave report for the employee (stubbed for now)
//Report LeaveData::generateEmpLeaveReport() const
//{
//    Report report; // Create a new report object
//    return report; // Return the report object
//}

// Getters for each type of leave balance
int LeaveData::getCasualLeaves() const
{
    return casualLeaves; // Return the number of casual leaves
}

int LeaveData::getEarnedLeaves() const
{
    return earnedLeaves; // Return the number of earned leaves
}

int LeaveData::getOfficialLeaves() const
{
    return officialLeaves; // Return the number of official leaves
}

int LeaveData::getUnpaidLeaves() const
{
    return unpaidLeaves; // Return the number of unpaid leaves
}


void LeaveData::setLeaves(int casual, int earned, int official, int unpaid)
{
    casualLeaves = casual;
    earnedLeaves = earned;
    officialLeaves = official;
    unpaidLeaves = unpaid;
}
