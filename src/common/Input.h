#pragma once
#include "Models.h"

// Basic stream input; reject trailing characters and recover from invalid input.
inline bool cleanLine() {
    string rest;
    getline(cin, rest);
    for (int i = 0; i < (int)rest.size(); i++)
        if (rest[i] != ' ' && rest[i] != '\t' && rest[i] != '\r') return false;
    return true;
}
inline bool readInt(string prompt, int& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (cleanLine()) return true;
        } else {
            if (cin.eof()) return false;
            cin.clear();
            string discarded;
            getline(cin, discarded);
        }
        if (cin.eof()) return false;
        cout << "Enter a valid integer.\n";
    }
}
inline bool readWeight(string prompt, double& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (cleanLine()) return true;
        } else {
            if (cin.eof()) return false;
            cin.clear();
            string discarded;
            getline(cin, discarded);
        }
        if (cin.eof()) return false;
        cout << "Enter a valid number.\n";
    }
}
inline bool readText(string prompt, string& value) {
    cout << prompt;
    if (!getline(cin, value)) return false;
    return true;
}
inline void result(bool success) {
    if (success) cout << "Operation successful.\n";
    else cout << "Rejected: invalid input or parcel state.\n";
}
