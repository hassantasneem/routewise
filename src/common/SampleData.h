#pragma once
#include <fstream>
#include "../records/RecordManager.h"
#include "../network/Graph.h"

// Simple counted text format: locations, roads, customers, then parcels.
// Intended for the supplied demo dataset, not permanent saving.
inline bool loadSample(Graph& graph, RecordManager& records) {
    if (graph.size() != 0 || records.customerCount() != 0 || records.parcelCount() != 0) {
        cout << "Sample loading requires an empty system. Restart to load it.\n";
        return false;
    }
    ifstream file("data/sample.txt");
    if (!file) {
        cout << "Cannot open data/sample.txt. Run from the project folder.\n";
        return false;
    }
    int count;
    if (!(file >> count) || count < 0) return false;
    for (int i = 0; i < count; i++) {
        string name;
        if (!getline(file >> ws, name) || !graph.addLocation(name)) return false;
    }
    if (!(file >> count) || count < 0) return false;
    for (int i = 0; i < count; i++) {
        int a, b, weight;
        if (!(file >> a >> b >> weight) || !graph.addRoad(a, b, weight)) return false;
    }
    if (!(file >> count) || count < 0) return false;
    for (int i = 0; i < count; i++) {
        Customer c;
        if (!(file >> c.id)) return false;
        if (!getline(file >> ws, c.name)) return false;
        if (!getline(file, c.phone)) return false;
        if (!getline(file, c.address)) return false;
        if (!records.addCustomer(c)) return false;
    }
    if (!(file >> count) || count < 0) return false;
    for (int i = 0; i < count; i++) {
        Parcel p;
        int a, b;
        if (!(file >> p.id >> p.customer >> a >> b >> p.weight >> p.priority)) return false;
        if (!graph.valid(a) || !graph.valid(b)) return false;
        p.source = graph.name(a);
        p.destination = graph.name(b);
        if (!records.addParcel(p)) return false;
    }
    cout << "Sample dataset loaded successfully.\n";
    return true;
}
