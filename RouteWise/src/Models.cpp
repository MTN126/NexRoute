#include "Models.h"

string toString(Status status)
{
    switch (status)
    {
    case REGISTERED:
        return "Registered";
        break;

    case PENDING:
        return "Pending";
        break;

    case IN_TRANSIT:
        return "In Transit";
        break;

    case DELIVERED:
        return "Delivered";
        break;
    }
    return "Unknonw";
}

Customer::Customer()
{
    CustomerID = "xxxxxxxx";
    name = "Unknown";
    phone = "xxxxxxxxxxx";
    address = "Unknown";
}

Parcel::Parcel()
{
    TrackingID = "xxxxxxxx";
    CustomerID = "xxxxxxxx";
    source = "Unknown";
    destination = "Unknown";
    weight = 0.0;
    priority = 0;
    arrivalSeq = 0;
    status = REGISTERED;
}

Operation::Operation()
{
    type = OP_DELIVER;
    parcel = nullptr;
    prevStatus = REGISTERED;
}