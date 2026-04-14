#pragma once
#ifndef NOTIFY_H
#define NOTIFY_H

#include <string>
#include <vector>
using namespace std;

class Notify
{
    int id;
    string notification;

public:
    Notify(int id, string message);
    void setID(int id);
    void setNotification(string notification);
    int getID();
    string getNotification();
    void saveToFile();
};

#endif