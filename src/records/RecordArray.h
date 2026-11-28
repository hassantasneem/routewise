#pragma once
#include "../common/Models.h"

// Owns all allocated records. Other structures only borrow Parcel pointers.
class RecordArray {
    struct Slot {
        Customer* customer;
        Parcel* parcel;
    };
    Slot* items;
    int capacity, customers, parcels;

    void grow() {
        int newCapacity = capacity * 2;
        Slot* larger = new Slot[newCapacity];
        for (int i = 0; i < customers; i++)
            larger[i].customer = items[i].customer;
        for (int i = 0; i < parcels; i++)
            larger[i].parcel = items[i].parcel;
        delete[] items;
        items = larger;
        capacity = newCapacity;
    }

public:
    RecordArray() {
        capacity = 8;
        customers = parcels = 0;
        items = new Slot[capacity];
    }
    ~RecordArray() {
        for (int i = 0; i < customers; i++) delete items[i].customer;
        for (int i = 0; i < parcels; i++) delete items[i].parcel;
        delete[] items;
    }
    int customerCount() { return customers; }
    int parcelCount() { return parcels; }
    Parcel* parcelAt(int i) { return items[i].parcel; }

    Customer* findCustomer(int id) {
        for (int i = 0; i < customers; i++)
            if (items[i].customer->id == id) return items[i].customer;
        return NULL;
    }
    bool addCustomer(Customer c) {
        if (c.id <= 0 || c.name.empty() || c.phone.empty() || c.address.empty())
            return false;
        if (findCustomer(c.id) != NULL) return false;
        if (customers == capacity) grow();
        items[customers].customer = new Customer(c);
        customers++;
        return true;
    }
    Parcel* addParcel(Parcel p) {
        if (parcels == capacity) grow();
        items[parcels].parcel = new Parcel(p);
        parcels++;
        return items[parcels - 1].parcel;
    }
};
