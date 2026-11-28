#pragma once
#include "../common/Models.h"

// Open addressing: on collision, check the next slot (linear probing).
class HashTable {
    struct Slot { Parcel* parcel; };
    Slot* table;
    int capacity, count;

    void place(Parcel* p) {
        int index = p->id % capacity;
        while (table[index].parcel != NULL)
            index = (index + 1) % capacity;
        table[index].parcel = p;
        count++;
    }
    void grow() {
        Slot* old = table;
        int oldCapacity = capacity;
        capacity = capacity * 2 + 1;
        table = new Slot[capacity];
        for (int i = 0; i < capacity; i++) table[i].parcel = NULL;
        count = 0;
        // Hash indices change when capacity changes: reinsert each record.
        for (int i = 0; i < oldCapacity; i++)
            if (old[i].parcel != NULL) place(old[i].parcel);
        delete[] old;
    }

public:
    HashTable() {
        capacity = 17;
        count = 0;
        table = new Slot[capacity];
        for (int i = 0; i < capacity; i++) table[i].parcel = NULL;
    }
    ~HashTable() { delete[] table; }

    Parcel* find(int id) {
        if (id <= 0) return NULL;
        int index = id % capacity;
        for (int i = 0; i < capacity; i++) {
            if (table[index].parcel == NULL) return NULL;
            if (table[index].parcel->id == id) return table[index].parcel;
            index = (index + 1) % capacity;
        }
        return NULL;
    }
    bool insert(Parcel* p) {
        if (p == NULL || p->id <= 0 || find(p->id) != NULL) return false;
        // Keep the load factor below about 70 percent.
        if ((count + 1) * 10 > capacity * 7) grow();
        place(p);
        return true;
    }
};
