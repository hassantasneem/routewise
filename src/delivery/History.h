#pragma once
#include "../common/Models.h"

// Doubly linked list: tail removal supports undo in constant time.
class History {
    struct Node {
        int id;
        Status before, after;
        Node* prev;
        Node* next;
    };
    Node* head;
    Node* tail;

public:
    History() { head = tail = NULL; }
    ~History() { while (tail != NULL) removeLast(); }
    void append(int id, Status before, Status after) {
        Node* node = new Node;
        node->id = id;
        node->before = before;
        node->after = after;
        node->prev = tail;
        node->next = NULL;
        if (tail == NULL) head = node;
        else tail->next = node;
        tail = node;
    }
    void removeLast() {
        if (tail == NULL) return;
        Node* old = tail;
        tail = tail->prev;
        if (tail == NULL) head = NULL;
        else tail->next = NULL;
        delete old;
    }
    void display() {
        cout << "\nDELIVERY HISTORY (oldest to newest)\n";
        if (head == NULL) cout << "No delivery history.\n";
        Node* current = head;
        while (current != NULL) {
            cout << current->id << " | " << statusName(current->before)
                 << " -> " << statusName(current->after) << '\n';
            current = current->next;
        }
    }
};
