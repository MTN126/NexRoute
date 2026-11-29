#pragma once

#include <iostream>
#include <string>
using namespace std;

enum Status{
    REGISTERED,
    PENDING,
    IN_TRANSIT,
    DELIVERED
};

string toString(Status status);

struct Customer
{
    string CustomerID;
    string name;
    string phone;
    string address;

    Customer();
};

struct Parcel
{
    string TrackingID;
    string CustomerID;
    string source;
    string destination;
    float weight;
    int priority;
    int arrivalSeq;
    Status status;

    Parcel();
};

enum OpType {
    OP_PROCESS_NORMAL,   
    OP_PROCESS_URGENT,   
    OP_DELIVER           
};

struct Operation {
    OpType  type;
    Parcel* parcel;       
    Status  prevStatus;  
    
    Operation();
};


