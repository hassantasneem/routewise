#pragma once

// BFS visits each vertex once, so a queue with V slots is sufficient.
class VertexQueue {
    int* items;
    int front, rear, capacity;
public:
    VertexQueue(int size) {
        capacity = size;
        items = new int[capacity];
        front = rear = 0;
    }
    ~VertexQueue() { delete[] items; }
    bool empty() { return front == rear; }
    void enqueue(int value) {
        if (rear < capacity) items[rear++] = value;
    }
    int dequeue() {
        if (empty()) return -1;
        return items[front++];
    }
};
