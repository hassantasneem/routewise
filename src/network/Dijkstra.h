#pragma once
#include "Graph.h"
#include <climits>

// Positive road weights; array-based minimum selection avoids STL heaps.
inline long long shortestRoute(Graph& graph, int source, int destination) {
    if (!graph.valid(source) || !graph.valid(destination)) return -1;
    int n = graph.size();
    const long long INF = LLONG_MAX / 4;
    long long* dist = new long long[n];
    int* parent = new int[n];
    bool* visited = new bool[n];
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    dist[source] = 0;
    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;
        if (u == destination) break;
        Graph::Edge* e = graph.neighbors(u);
        while (e != NULL) {
            if (!visited[e->to] && dist[u] + e->weight < dist[e->to]) {
                dist[e->to] = dist[u] + e->weight;
                parent[e->to] = u;
            }
            e = e->next;
        }
    }
    long long result = dist[destination];
    if (result == INF) {
        cout << "No route available.\n";
        result = -1;
    } else {
        // Store the reversed parent chain and print it backwards.
        int* path = new int[n];
        int length = 0;
        for (int v = destination; v != -1; v = parent[v]) path[length++] = v;
        cout << "Recommended route: ";
        for (int i = length - 1; i >= 0; i--) {
            cout << graph.name(path[i]);
            if (i > 0) cout << " -> ";
        }
        cout << "\nTotal distance: " << result << " km\n";
        delete[] path;
    }
    delete[] dist;
    delete[] parent;
    delete[] visited;
    return result;
}
