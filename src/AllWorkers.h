#pragma once
#ifndef ALLWORKERS_H
#define ALLWORKERS_H
#include<string>
using namespace std;


class AllWorkers {
protected:

    string name;
    string cnic;

public:
    AllWorkers();
    AllWorkers(const string& name, const string& cnic);
    virtual ~AllWorkers() = default;
    virtual string getName() const;
    virtual void setName(const string& name);
    virtual string getCNIC() const;
    virtual void setCNIC(const string& cnic);
    virtual bool saveDataToFile() = 0;
};

#endif 