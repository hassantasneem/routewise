#pragma once
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Customer {
    int id;
    string name, phone, address;
};

enum Status { Registered, Pending, Dispatched, Delivered };

inline string statusName(Status status) {
    if (status == Registered) return "Registered";
    if (status == Pending) return "Pending";
    if (status == Dispatched) return "Dispatched";
    return "Delivered";
}

struct Parcel {
    int id, customer;
    string source, destination;
    double weight;
    int priority;
    Status status;
};

inline void printParcel(Parcel* p) {
    if (p == NULL) {
        cout << "Parcel not found.\n";
        return;
    }
    cout << "Tracking #" << p->id << " | Customer #" << p->customer
         << " | " << p->source << " -> " << p->destination
         << " | " << p->weight << " kg | Priority " << p->priority
         << " | " << statusName(p->status) << '\n';
}
