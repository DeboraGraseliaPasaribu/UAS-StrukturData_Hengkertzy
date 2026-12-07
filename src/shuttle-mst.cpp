#include <iostream>
#include <vector>
#include <queue>
#include <functional>

using namespace std;

// MATERI 7: MINIMUM SPANNING TREE (Prim) - Perencanaan Jalur Shuttle Bus Minimum (Titik 0-9)
void mstPrim(const vector<vector<pair<int, int>>>& graf) {
    vector<bool> visited(10, false);
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    int totalBobot = 0;
    
    visited[0] = true;
    for (const auto& edge : graf[0]) {
        pq.push({edge.second, {0, edge.first}});
    }
    
    cout << "\n--- JALUR SHUTTLE BUS MINIMUM (MST) ---\n";
    int countEdge = 0;
    while (!pq.empty() && countEdge < 9) {
        int w = pq.top().first;
        int u = pq.top().second.first;
        int v = pq.top().second.second;
        pq.pop();
        
        if (!visited[v]) {
            visited[v] = true;
            cout << "Rute: " << u << " -> " << v << " (" << w << " km)\n";
            totalBobot += w;
            countEdge++;
            
            for (const auto& edge : graf[v]) {
                if (!visited[edge.first]) {
                    pq.push({edge.second, {v, edge.first}});
                }
            }
        }
    }
    cout << "Total jarak minimum shuttle: " << totalBobot << " km\n";
}