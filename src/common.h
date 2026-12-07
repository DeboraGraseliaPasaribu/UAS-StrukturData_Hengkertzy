#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <queue>
#include <stack>
#include <iomanip>
#include <limits>
#include <climits>

using namespace std;

struct PaketWisata {
    int id;
    string nama;
    string kategori;
    int harga;
};

struct RiwayatBooking {
    string id_booking;
    vector<PaketWisata> paket;
    int total;
};

// Dataset 1: Paket Wisata 
inline vector<PaketWisata> paket_wisata = {
    {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
    {202, "Camping Bukit Holbung", "Alam", 200000},
    {203, "Snorkeling Pulau Weh", "Alam", 350000},
    {204, "Sunrise Gunung Sibayak", "Alam", 175000},
    {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
    {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
    {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
    {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
    {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
    {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
    {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
    {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
    {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
    {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
    {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
    {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
    {217, "Wahana Air Waterpark", "Hiburan", 100000},
    {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
    {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
    {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
};

// Dataset 2: Graf Rute Wisata 
inline vector<vector<pair<int, int>>> graf(10);
const int TARIF_KM = 3500;

// Inisialisasi Graf
inline void inisialisasiGraf() {
    for (int i = 0; i < 10; ++i) {
        graf[i].clear();
    }

    auto addEdge = [](int u, int v, int w) {
        graf[u].push_back({v, w});
        graf[v].push_back({u, w});
    };

    addEdge(0, 1, 5); addEdge(0, 4, 7); addEdge(0, 2, 3);
    addEdge(1, 3, 4); addEdge(1, 5, 6);
    addEdge(2, 4, 2); addEdge(2, 6, 9);
    addEdge(3, 5, 3); addEdge(3, 7, 8);
    addEdge(4, 6, 5); addEdge(4, 8, 6);
    addEdge(5, 7, 4); addEdge(5, 9, 7);
    addEdge(6, 8, 3);
    addEdge(7, 9, 2);
    addEdge(8, 9, 5);

    // Urutkan tetangga agar hasil BFS/DFS konsisten
    for (int i = 0; i < 10; ++i) {
        sort(graf[i].begin(), graf[i].end());
    }
}

#endif 