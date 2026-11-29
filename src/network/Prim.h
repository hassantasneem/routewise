#pragma once
#include "Graph.h"
#include <climits>

inline long long minimumNetwork(Graph& graph) {
    int n = graph.size();
    if (n == 0) {
        cout << "Network empty.\n";
        return -1;
    }
    const long long INF = LLONG_MAX / 4;
    long long* key = new long long[n];
    int* parent = new int[n];
    bool* selected = new bool[n];
    for (int i = 0; i < n; i++) {
        key[i] = INF;
        parent[i] = -1;
        selected[i] = false;
    }
    key[0] = 0;
    long long total = 0;
    int count = 0;
    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!selected[i] && (u == -1 || key[i] < key[u])) u = i;
        if (u == -1 || key[u] == INF) break;
        selected[u] = true;
        count++;
        total += key[u];
        for (int v = 0; v < n; v++) {
            int weight = graph.distance(u, v);
            if (!selected[v] && weight > 0 && weight < key[v]) {
                key[v] = weight;
                parent[v] = u;
            }
        }
    }
    if (count != n) {
        cout << "Network disconnected: no spanning tree exists.\n";
        total = -1;
    } else {
        cout << "MINIMUM DELIVERY NETWORK (Prim)\n";
        for (int i = 1; i < n; i++)
            cout << graph.name(parent[i]) << " -- " << graph.name(i)
                 << " : " << key[i] << " km\n";
        cout << "Total network cost: " << total << " km\n";
    }
    delete[] key;
    delete[] parent;
    delete[] selected;
    return total;
}
