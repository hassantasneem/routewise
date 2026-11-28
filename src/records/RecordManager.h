#pragma once
#include "RecordArray.h"
#include "HashTable.h"
#include "BST.h"
#include "AVL.h"

class RecordManager {
    // The owner is declared first so it is destroyed last.
    RecordArray records;
    HashTable hash;
    BST bst;
    AVL avl;

public:
    bool addCustomer(Customer c) { return records.addCustomer(c); }
    bool addParcel(Parcel p) {
        if (p.id <= 0 || hash.find(p.id) != NULL) return false;
        if (records.findCustomer(p.customer) == NULL) return false;
        if (p.source.empty() || p.destination.empty() || p.source == p.destination)
            return false;
        if (!(p.weight > 0) || p.priority < 1 || p.priority > 5) return false;
        p.status = Registered;
        Parcel* stored = records.addParcel(p);
        hash.insert(stored);
        bst.insert(stored);
        avl.insert(stored);
        return true;
    }
    Parcel* find(int id) { return hash.find(id); }
    int customerCount() { return records.customerCount(); }
    int parcelCount() { return records.parcelCount(); }
    void display() {
        cout << "\nPARCEL RECORDS (BST inorder)\n";
        if (parcelCount() == 0) cout << "No parcels registered.\n";
        bst.display();
    }
    void compare(int id) {
        int bstCount, avlCount;
        Parcel* found = bst.find(id, bstCount);
        avl.find(id, avlCount);
        cout << "BST height: " << bst.height() << " | AVL height: " << avl.height()
             << " (levels)\n";
        cout << "Search #" << id << ": ";
        if (found != NULL) cout << "found";
        else cout << "not found";
        cout << " | BST comparisons: " << bstCount
             << " | AVL comparisons: " << avlCount << '\n';
        cout << "AVL inorder: ";
        avl.display();
    }
    void statistics(int locations) {
        int counts[4] = {0, 0, 0, 0};
        for (int i = 0; i < parcelCount(); i++)
            counts[records.parcelAt(i)->status]++;
        cout << "Customers: " << customerCount() << " | Parcels: " << parcelCount()
             << " | Locations: " << locations << '\n';
        for (int i = 0; i < 4; i++)
            cout << statusName(Status(i)) << ": " << counts[i] << '\n';
    }
};
