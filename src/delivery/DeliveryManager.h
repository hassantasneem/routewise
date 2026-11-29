#pragma once
#include "Queue.h"
#include "MaxHeap.h"
#include "UndoStack.h"
#include "History.h"

class DeliveryManager {
    Queue normal;
    MaxHeap urgent;
    UndoStack undoStack;
    History history;
    long long sequence;

    void change(Request r, Status next, Action action) {
        Operation op;
        op.request = r;
        op.previous = r.parcel->status;
        op.action = action;
        undoStack.push(op);
        history.append(r.parcel->id, r.parcel->status, next);
        r.parcel->status = next;
    }

public:
    DeliveryManager() { sequence = 0; }
    bool schedule(Parcel* p, bool isUrgent) {
        if (p == NULL || p->status != Registered) return false;
        Request r;
        r.parcel = p;
        r.arrival = ++sequence;
        if (isUrgent) {
            urgent.push(r);
            change(r, Pending, AddUrgent);
        } else {
            normal.enqueue(r);
            change(r, Pending, AddNormal);
        }
        return true;
    }
    // Inspect without removing: the menu checks that a route exists first.
    Parcel* nextParcel() {
        Request r;
        if (urgent.peek(r)) return r.parcel;
        if (normal.peek(r)) return r.parcel;
        return NULL;
    }
    Parcel* dispatch() {
        Request r;
        if (urgent.pop(r)) {
            change(r, Dispatched, DispatchUrgent);
            cout << "Dispatched (urgent): ";
        } else if (normal.dequeue(r)) {
            change(r, Dispatched, DispatchNormal);
            cout << "Dispatched (normal): ";
        } else return NULL;
        printParcel(r.parcel);
        return r.parcel;
    }
    bool deliver(Parcel* p) {
        if (p == NULL || p->status != Dispatched) return false;
        Request r;
        r.parcel = p;
        r.arrival = 0;
        change(r, Delivered, MarkDelivered);
        return true;
    }
    bool undo() {
        Operation op;
        if (!undoStack.pop(op)) return false;
        Parcel* p = op.request.parcel;
        if (op.action == AddNormal) normal.remove(p);
        else if (op.action == AddUrgent) urgent.remove(p);
        else if (op.action == DispatchNormal) normal.restoreFront(op.request);
        else if (op.action == DispatchUrgent) urgent.push(op.request);
        // Undo delivery requires only the old status and history restoration.
        p->status = op.previous;
        history.removeLast();
        cout << "Restored #" << p->id << " to " << statusName(p->status) << ".\n";
        return true;
    }
    void pending() {
        cout << "NORMAL FIFO (" << normal.size() << ")\n";
        normal.display();
        cout << "URGENT (heap order, root first; " << urgent.size() << ")\n";
        urgent.display();
    }
    void showHistory() { history.display(); }
};
