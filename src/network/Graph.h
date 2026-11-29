#pragma once
#include "../common/Models.h"

// Undirected weighted graph. Each road is stored in both representations.
class Graph {
public:
    struct Edge {
        int to, weight;
        Edge* next;
    };
private:
    struct Vertex {
        string name;
        Edge* head;
    };
    Vertex* vertices;
    int* matrix;
    int count, capacity;

    void grow() {
        int largerCapacity = capacity * 2;
        Vertex* larger = new Vertex[largerCapacity];
        int* newMatrix = new int[largerCapacity * largerCapacity];
        for (int i = 0; i < largerCapacity * largerCapacity; i++) newMatrix[i] = 0;
        for (int i = 0; i < count; i++) {
            larger[i] = vertices[i];
            for (int j = 0; j < count; j++)
                newMatrix[i * largerCapacity + j] = matrix[i * capacity + j];
        }
        delete[] vertices;
        delete[] matrix;
        vertices = larger;
        matrix = newMatrix;
        capacity = largerCapacity;
    }
    // Sorted singly linked adjacency list gives deterministic traversal order.
    void link(int from, int to, int weight) {
        Edge* previous = NULL;
        Edge* current = vertices[from].head;
        while (current != NULL && current->to < to) {
            previous = current;
            current = current->next;
        }
        if (current != NULL && current->to == to) {
            current->weight = weight;
            return;
        }
        Edge* fresh = new Edge;
        fresh->to = to;
        fresh->weight = weight;
        fresh->next = current;
        if (previous == NULL) vertices[from].head = fresh;
        else previous->next = fresh;
    }

public:
    Graph() {
        count = 0;
        capacity = 8;
        vertices = new Vertex[capacity];
        matrix = new int[capacity * capacity];
        for (int i = 0; i < capacity * capacity; i++) matrix[i] = 0;
    }
    ~Graph() {
        for (int i = 0; i < count; i++) {
            Edge* current = vertices[i].head;
            while (current != NULL) {
                Edge* old = current;
                current = current->next;
                delete old;
            }
        }
        delete[] vertices;
        delete[] matrix;
    }
    int size() { return count; }
    bool valid(int i) { return i >= 0 && i < count; }
    string name(int i) {
        if (!valid(i)) return "";
        return vertices[i].name;
    }
    int findLocation(string name) {
        for (int i = 0; i < count; i++)
            if (vertices[i].name == name) return i;
        return -1;
    }
    bool addLocation(string name) {
        if (name.empty() || findLocation(name) != -1) return false;
        if (count == capacity) grow();
        vertices[count].name = name;
        vertices[count].head = NULL;
        count++;
        return true;
    }
    bool addRoad(int a, int b, int weight) {
        if (!valid(a) || !valid(b) || a == b || weight <= 0) return false;
        matrix[a * capacity + b] = weight;
        matrix[b * capacity + a] = weight;
        link(a, b, weight);
        link(b, a, weight);
        return true;
    }
    int distance(int a, int b) { return matrix[a * capacity + b]; }
    Edge* neighbors(int i) { return vertices[i].head; }
    void locations() {
        if (count == 0) cout << "No locations. Add locations first.\n";
        for (int i = 0; i < count; i++) cout << i << ". " << name(i) << '\n';
    }
    void display() {
        cout << "\nADJACENCY LIST\n";
        for (int i = 0; i < count; i++) {
            cout << name(i);
            for (Edge* e = neighbors(i); e != NULL; e = e->next)
                cout << " -> " << name(e->to) << " (" << e->weight << ")";
            cout << '\n';
        }
        cout << "\nADJACENCY MATRIX (0 = no direct road)\n" << setw(6) << "";
        for (int i = 0; i < count; i++) cout << setw(8) << i;
        cout << '\n';
        for (int i = 0; i < count; i++) {
            cout << setw(6) << i;
            for (int j = 0; j < count; j++) cout << setw(8) << distance(i, j);
            cout << '\n';
        }
        locations();
    }
};
