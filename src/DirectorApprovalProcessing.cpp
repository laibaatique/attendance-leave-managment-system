#include"DirectorApprovalProcessing.h"
#include<iostream>
using namespace std;

DirectorApprovalProcessing::DirectorApprovalProcessing()
{
    leaveApproval = nullptr;
}

DirectorApprovalProcessing::~DirectorApprovalProcessing()
{
    leaveApproval = nullptr;
}

bool DirectorApprovalProcessing::approveLeave(vector<LeaveApplication*>directorApplications)
{
    if (directorApplications.size() == 0)
    {
        return false;
    }
    // Display each application in the filtered list
    for (int i = 0; i < directorApplications.size(); ++i)
    {
        cout << endl
            << i + 1 << ". Employee ID: " << directorApplications[i]->getEmployeeID()
            << ", Leave Type: " << directorApplications[i]->getType()
            << ", Leave Reason: " << directorApplications[i]->getReason() << ", Start Date: " << directorApplications[i]->getStartDate() << ", End Date: " << directorApplications[i]->getEndDate() << endl;
    }

    // Loop to process user inputs for approving/rejecting leave applications
    while (true)
    {
        cout << "\nEnter the number of the application you want to process (or 0 to exit): ";
        char choice;
        cin >> choice;

        if (choice == '0') // Exit if the user enters 0
        {
            cout << "Exiting leave processing." << endl;
            break;
        }

        int applicationChoice = choice - '0'; // Convert the choice to an integer
        if (applicationChoice < 1 || applicationChoice > directorApplications.size())
        {
            cout << "Invalid choice. Please try again." << endl;
            continue;
        }

        LeaveApplication* chosenApplication = directorApplications[applicationChoice - 1];

        // Display selected leave application details
        cout << "You selected the leave application from Employee ID: " << chosenApplication->getEmployeeID() << endl;

        // Prompt the user to approve or reject the leave
        cout << "Enter 'A' to approve or 'R' to reject: ";
        char action;
        cin >> action;

        LeaveApprovalInterface* leaveApproval;

        // Process approval action
        if (action == 'A' || action == 'a')
        {
            // Determine the type of leave and cast to the appropriate type
            if (chosenApplication->getType() == "casual" || chosenApplication->getType() == "Casual")
            {
                leaveApproval = dynamic_cast<CasualLeave*>(chosenApplication->getLeave());
            }
            else if (chosenApplication->getType() == "earned" || chosenApplication->getType() == "Earned")
            {
                leaveApproval = dynamic_cast<EarnedLeave*>(chosenApplication->getLeave());
            }
            else if (chosenApplication->getType() == "official" || chosenApplication->getType() == "Official")
            {
                leaveApproval = dynamic_cast<OfficialLeave*>(chosenApplication->getLeave());
            }
            else
            {
                leaveApproval = dynamic_cast<UnpaidLeave*>(chosenApplication->getLeave());
            }

            bool status = leaveApproval->approveLeave(); // Approve the leave
            if (status)
            {
                cout << "Leave application approved." << endl;
                string notification = "Your " + chosenApplication->getType() + " leave for date \"" + chosenApplication->getStartDate() + " to " + chosenApplication->getEndDate() + "\" is approved by director";
                chosenApplication->getEmployee()->setNotification(notification); // Notify the employee
            }
            else
            {
                continue;
            }
        }
        else if (action == 'R' || action == 'r') // Process rejection action
        {
            // Similar leave type casting as approval
            if (chosenApplication->getType() == "casual" || chosenApplication->getType() == "Casual")
            {
                leaveApproval = dynamic_cast<CasualLeave*>(chosenApplication->getLeave());
            }
            else if (chosenApplication->getType() == "earned" || chosenApplication->getType() == "Earned")
            {
                leaveApproval = dynamic_cast<EarnedLeave*>(chosenApplication->getLeave());
            }
            else if (chosenApplication->getType() == "official" || chosenApplication->getType() == "Official")
            {
                leaveApproval = dynamic_cast<OfficialLeave*>(chosenApplication->getLeave());
            }
            else
            {
                leaveApproval = dynamic_cast<UnpaidLeave*>(chosenApplication->getLeave());
            }

            bool status = leaveApproval->rejectLeave(); // Reject the leave
            if (status)
            {
                cout << "Leave application rejected." << endl;
                string notification = "Your " + chosenApplication->getType() + " leave for date \"" + chosenApplication->getStartDate() + " to " + chosenApplication->getEndDate() + "\" is rejected by director";
                chosenApplication->getEmployee()->setNotification(notification); // Notify the employee
            }
            else
            {
                continue;
            }
        }
        else // Handle invalid action inputs
        {
            cout << "Invalid action. Please try again." << endl;
            continue;
        }

        // Remove the processed application from the list
        directorApplications.erase(directorApplications.begin() + (applicationChoice - 1));

        // Check if any pending applications remain
        if (directorApplications.empty())
        {
            cout << "\nAll pending leave applications have been processed." << endl;
            break;
        }

        // Display remaining pending applications
        cout << "\nRemaining Pending Leave Applications:" << endl;
        for (int i = 0; i < directorApplications.size(); ++i)
        {
            cout << i + 1 << ". Employee ID: " << directorApplications[i]->getEmployeeID()
                << ", Leave Reason: " << directorApplications[i]->getReason() << endl;
        }

        //  pendingLeaves->removeLeaveApplication(chosenApplication); // Remove the application from pending leaves
    }
    return true;
}
