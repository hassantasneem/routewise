#pragma once
#include "Request.h"

// Record the information needed to reverse each kind of status transition.
enum Action { AddNormal, AddUrgent, DispatchNormal, DispatchUrgent, MarkDelivered };
struct Operation {
    Request request;
    Status previous;
    Action action;
};

class UndoStack {
    struct Node {
        Operation operation;
        Node* next;
    };
    Node* top;

public:
    UndoStack() { top = NULL; }
    ~UndoStack() {
        Operation unused;
        while (pop(unused)) {}
    }
    void push(Operation op) {
        Node* node = new Node;
        node->operation = op;
        node->next = top;
        top = node;
    }
    bool pop(Operation& op) {
        if (top == NULL) return false;
        Node* old = top;
        op = old->operation;
        top = old->next;
        delete old;
        return true;
    }
};
