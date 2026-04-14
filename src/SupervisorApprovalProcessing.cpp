#include "SupervisorApprovalProcessing.h"
#include <iostream>
using namespace std;

// Constructor to initialize leaveApproval to nullptr
SupervisorApprovalProcessing::SupervisorApprovalProcessing()
{
    leaveApproval = nullptr; // Initially, no leave is being processed
}

// Destructor to clean up
SupervisorApprovalProcessing::~SupervisorApprovalProcessing()
{
    leaveApproval = nullptr; // Ensures the pointer does not hold a dangling reference
}

// Function to process the approval of leave applications
bool SupervisorApprovalProcessing::approveLeave(vector<LeaveApplication*> matchedApplications)
{
    // Return false if there are no matched applications
    if (matchedApplications.size() == 0)
    {
        return false;
    }

    // If there are matched applications, proceed to process them
    if (!matchedApplications.empty())
    {
        // Display all matched applications
        for (int i = 0; i < matchedApplications.size(); ++i)
        {
            cout << i + 1 << ". Employee ID: " << matchedApplications[i]->getEmployeeID()
                << ", Type : " << matchedApplications[i]->getType()
                << ", Leave Reason: " << matchedApplications[i]->getReason()
                << ", Start Date : " << matchedApplications[i]->getStartDate()
                << ", End Date : " << matchedApplications[i]->getEndDate() << endl;
        }

        // Loop for user to process leave applications
        while (true)
        {
            cout << "Enter the number of the application you want to process (or 0 to exit): ";
            char choice;
            cin >> choice;

            // Exit if the user chooses 0
            if (choice == '0')
            {
                cout << "Exiting leave processing." << endl;
                break;
            }

            // Validate the user's choice
            if (choice - '0' < 1 || choice - '0' > matchedApplications.size())
            {
                cout << "Invalid choice. Please try again." << endl;
                continue;
            }

            // Get the chosen leave application
            LeaveApplication* chosenApplication = matchedApplications[choice - '0' - 1];

            // Display the selected application's details
            cout << "You selected the leave application from Employee ID: " << chosenApplication->getEmployeeID() << endl;
            cout << "Enter 'A' to approve or 'R' to reject: ";
            char action;
            cin >> action;

            bool status;

            // If action is approval
            if (action == 'A' || action == 'a')
            {
                // Process based on the leave type
                if (chosenApplication->getType() == "casual" || chosenApplication->getType() == "Casual")
                {
                    leaveApproval = dynamic_cast<CasualLeave*>(chosenApplication->getLeave());
                    status = leaveApproval->approveLeave(); // Approve casual leave
                }
                else if (chosenApplication->getType() == "earned" || chosenApplication->getType() == "Earned")
                {
                    leaveApproval = dynamic_cast<EarnedLeave*>(chosenApplication->getLeave());
                    // For earned leave longer than 4 days, require director approval
                    if (chosenApplication->getLeave()->getDuration() > 4)
                    {
                        chosenApplication->setApprovalByDirector(true);
                        status = true; // Mark as approved by supervisor
                    }
                    else
                    {
                        status = leaveApproval->approveLeave();
                    }
                }
                else if (chosenApplication->getType() == "official" || chosenApplication->getType() == "Official")
                {
                    leaveApproval = dynamic_cast<OfficialLeave*>(chosenApplication->getLeave());
                    status = leaveApproval->approveLeave(); // Approve official leave
                }
                else
                {
                    leaveApproval = dynamic_cast<UnpaidLeave*>(chosenApplication->getLeave());
                    // For unpaid leave longer than 4 days, require director approval
                    if (chosenApplication->getLeave()->getDuration() > 4)
                    {
                        chosenApplication->setApprovalByDirector(true);
                        status = true;
                    }
                    else
                    {
                        status = leaveApproval->approveLeave();
                    }
                }

                // Notify the employee about approval
                if (status == true)
                {
                    if (chosenApplication->getApprovalByDirector() == true)
                    {
                        // Notify that director's approval is still pending
                        string notification = "Your " + chosenApplication->getType() + " leave for date \"" +
                            chosenApplication->getStartDate() + " to " + chosenApplication->getEndDate() +
                            "\" is approved by Supervisor. Still waiting for director's approval";
                        chosenApplication->getEmployee()->setNotification(notification);
                    }
                    else
                    {
                        // Notify that the leave is fully approved
                        string notification = "Your " + chosenApplication->getType() + " leave for date \"" +
                            chosenApplication->getStartDate() + " to " + chosenApplication->getEndDate() +
                            "\" is approved by Supervisor";
                        chosenApplication->getEmployee()->setNotification(notification);
                    }
                }
                else
                {
                    continue; // Leave not approved, continue processing
                }
            }
            // If action is rejection
            else if (action == 'R' || action == 'r')
            {
                // Determine leave type and reject the application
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

                // Reject the leave and notify the employee
                status = leaveApproval->rejectLeave();
                if (status == true)
                {
                    string notification = "Your " + chosenApplication->getType() + " leave for date \"" +
                        chosenApplication->getStartDate() + " to " + chosenApplication->getEndDate() +
                        "\" is rejected";
                    chosenApplication->getEmployee()->setNotification(notification);
                }
                else
                {
                    continue;
                }
            }
            else
            {
                cout << "Invalid action. Please try again." << endl;
                continue;
            }

            // Remove the processed application from the list
            matchedApplications.erase(matchedApplications.begin() + (choice - '0' - 1));

            // Exit if all applications are processed
            if (matchedApplications.empty())
            {
                cout << "All pending leave applications have been processed." << endl;
                break;
            }

            // Display remaining applications
            cout << "\nRemaining Pending Leave Applications:" << endl;
            for (int i = 0; i < matchedApplications.size(); ++i)
            {
                cout << i + 1 << ". Employee ID: " << matchedApplications[i]->getEmployeeID()
                    << ", Leave Reason: " << matchedApplications[i]->getReason() << endl;
            }
        }
    }
    return true;
}
