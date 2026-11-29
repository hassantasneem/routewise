#pragma once
#include "Request.h"

class Queue {
    struct Node {
        Request request;
        Node* next;
    };
    Node* front;
    Node* rear;
    int count;

public:
    Queue() { front = rear = NULL; count = 0; }
    ~Queue() {
        Request unused;
        while (dequeue(unused)) {}
    }
    bool empty() { return front == NULL; }
    int size() { return count; }
    void enqueue(Request r) {
        Node* node = new Node;
        node->request = r;
        node->next = NULL;
        if (rear == NULL) front = node;
        else rear->next = node;
        rear = node;
        count++;
    }
    // Restore a previously dispatched request at the front during undo.
    void restoreFront(Request r) {
        Node* node = new Node;
        node->request = r;
        node->next = front;
        front = node;
        if (rear == NULL) rear = node;
        count++;
    }
    bool peek(Request& r) {
        if (empty()) return false;
        r = front->request;
        return true;
    }
    bool dequeue(Request& r) {
        if (!peek(r)) return false;
        Node* old = front;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete old;
        count--;
        return true;
    }
    bool remove(Parcel* parcel) {
        Node* previous = NULL;
        Node* current = front;
        while (current != NULL) {
            if (current->request.parcel == parcel) {
                if (previous == NULL) front = current->next;
                else previous->next = current->next;
                if (rear == current) rear = previous;
                delete current;
                count--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }
    void display() {
        Node* current = front;
        while (current != NULL) {
            printParcel(current->request.parcel);
            current = current->next;
        }
    }
};
