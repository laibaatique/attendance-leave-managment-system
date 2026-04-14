#pragma once
#ifndef REPORT_H
#define REPORT_H

#include <string>
using namespace std;

class Report
{
public:
    // Constructor
    Report();
    Report(string content);
    Report(int id, string date, string content);

    // Display function
    //void showContent() const;
    void displayReport();
    void setContent(string content);
    void saveToFile();

private:
    static int count;
    int reportID;
    string content;
    string date;
};

#endif // REPORT_H
