#include "common.h"

void jalankanBFS(int startNode = 0) {
    if (startNode < 0 || startNode >= static_cast<int>(graf.size())) {
        cout << "Titik awal tidak valid!\n";
        return;
    }

    vector<bool> visited(graf.size(), false);
    queue<int> antrean;

    visited[startNode] = true;
    antrean.push(startNode);

    cout << "\n=== Simulasi Kunjungan Wisata (BFS) dari Titik " << startNode << " ===\n";
    int langkah = 1;
    while (!antrean.empty()) {
        int curr = antrean.front();
        antrean.pop();

        cout << langkah++ << ". Titik " << curr << "\n";

        for (const auto& tetangga : graf[curr]) {
            int nextNode = tetangga.first;
            if (!visited[nextNode]) {
                visited[nextNode] = true;
                antrean.push(nextNode);
            }
        }
    }
}

void dfsRekursif(int curr, vector<bool>& visited, int& langkah) {
    visited[curr] = true;
    cout << langkah++ << ". Titik " << curr << "\n";

    for (const auto& tetangga : graf[curr]) {
        int nextNode = tetangga.first;
        if (!visited[nextNode]) {
            dfsRekursif(nextNode, visited, langkah);
        }
    }
}

void jalankanDFS(int startNode = 0) {
    if (startNode < 0 || startNode >= static_cast<int>(graf.size())) {
        cout << "Titik awal tidak valid!\n";
        return;
    }

    vector<bool> visited(graf.size(), false);
    int langkah = 1;

    cout << "\n=== Simulasi Kunjungan Wisata (DFS) dari Titik " << startNode << " ===\n";
    dfsRekursif(startNode, visited, langkah);
}

void menuBFSDFS() {
    int pilihan;
    cout << "\n--- Fitur 5: Simulasi Urutan Kunjungan (BFS & DFS) ---\n";
    cout << "1. Traversal BFS (mulai dari Titik 0)\n";
    cout << "2. Traversal DFS (mulai dari Titik 0)\n";
    cout << "3. Keduanya (BFS lalu DFS)\n";
    cout << "Pilih opsi: ";
    cin >> pilihan;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid!\n";
        return;
    }

    if (pilihan == 1) {
        jalankanBFS(0);
    } else if (pilihan == 2) {
        jalankanDFS(0);
    } else if (pilihan == 3) {
        jalankanBFS(0);
        jalankanDFS(0);
    } else {
        cout << "Pilihan tidak tersedia.\n";
    }
}