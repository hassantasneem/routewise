#pragma once
#include "Request.h"

class MaxHeap {
    Request* items;
    int count, capacity;

    void grow() {
        Request* larger = new Request[capacity * 2];
        for (int i = 0; i < count; i++) larger[i] = items[i];
        delete[] items;
        items = larger;
        capacity *= 2;
    }
    void swapItems(int a, int b) {
        Request temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }
    void up(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!higherPriority(items[i], items[parent])) break;
            swapItems(i, parent);
            i = parent;
        }
    }
    void down(int i) {
        while (true) {
            int best = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            if (left < count && higherPriority(items[left], items[best])) best = left;
            if (right < count && higherPriority(items[right], items[best])) best = right;
            if (best == i) break;
            swapItems(i, best);
            i = best;
        }
    }
    void erase(int i) {
        items[i] = items[count - 1];
        count--;
        if (i >= count) return;
        if (i > 0 && higherPriority(items[i], items[(i - 1) / 2])) up(i);
        else down(i);
    }

public:
    MaxHeap() { count = 0; capacity = 8; items = new Request[capacity]; }
    ~MaxHeap() { delete[] items; }
    bool empty() { return count == 0; }
    int size() { return count; }
    void push(Request r) {
        if (count == capacity) grow();
        items[count] = r;
        count++;
        up(count - 1);
    }
    bool peek(Request& r) {
        if (empty()) return false;
        r = items[0];
        return true;
    }
    bool pop(Request& r) {
        if (!peek(r)) return false;
        erase(0);
        return true;
    }
    bool remove(Parcel* p) {
        for (int i = 0; i < count; i++) {
            if (items[i].parcel == p) {
                erase(i);
                return true;
            }
        }
        return false;
    }
    void display() {
        for (int i = 0; i < count; i++) printParcel(items[i].parcel);
    }
};
