#pragma once
#include "Graph.h"
#include "VertexQueue.h"

// A DFS frame remembers where to resume scanning a vertex's adjacency list.
class DFSStack {
    struct Frame {
        Graph::Edge* next;
    };
    Frame* items;
    int top;
public:
    DFSStack(int size) { items = new Frame[size]; top = -1; }
    ~DFSStack() { delete[] items; }
    bool empty() { return top == -1; }
    void push(Graph::Edge* edge) { items[++top].next = edge; }
    void pop() { if (!empty()) top--; }
    Graph::Edge* nextEdge() {
        if (empty()) return NULL;
        Graph::Edge* edge = items[top].next;
        if (edge != NULL) items[top].next = edge->next;
        return edge;
    }
};

inline bool bfs(Graph& graph, int source, int destination) {
    if (!graph.valid(source) || !graph.valid(destination)) return false;
    bool* visited = new bool[graph.size()];
    for (int i = 0; i < graph.size(); i++) visited[i] = false;
    VertexQueue queue(graph.size());
    visited[source] = true;
    queue.enqueue(source);
    cout << "BFS: ";
    while (!queue.empty()) {
        int u = queue.dequeue();
        cout << graph.name(u) << "  ";
        Graph::Edge* e = graph.neighbors(u);
        while (e != NULL) {
            if (!visited[e->to]) {
                visited[e->to] = true;
                queue.enqueue(e->to);
            }
            e = e->next;
        }
    }
    bool reachable = visited[destination];
    delete[] visited;
    cout << "\nDestination ";
    if (reachable) cout << "reachable.\n";
    else cout << "unreachable.\n";
    return reachable;
}

inline bool dfs(Graph& graph, int source, int destination) {
    if (!graph.valid(source) || !graph.valid(destination)) return false;
    bool* visited = new bool[graph.size()];
    for (int i = 0; i < graph.size(); i++) visited[i] = false;
    DFSStack stack(graph.size());
    visited[source] = true;
    cout << "DFS: " << graph.name(source) << "  ";
    stack.push(graph.neighbors(source));
    while (!stack.empty()) {
        Graph::Edge* e = stack.nextEdge();
        if (e == NULL) stack.pop();
        else if (!visited[e->to]) {
            visited[e->to] = true;
            cout << graph.name(e->to) << "  ";
            stack.push(graph.neighbors(e->to));
        }
    }
    bool reachable = visited[destination];
    delete[] visited;
    cout << "\nDestination ";
    if (reachable) cout << "reachable.\n";
    else cout << "unreachable.\n";
    return reachable;
}
