#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <queue>
#include <stack>
#include <functional>
#include <iomanip>
#include <limits>
#include <climits>

using namespace std;

// =========================================================================
// STRUKTUR DATA & DATASET (VERSI B - NUSANTARA TOUR & TRAVEL)
// =========================================================================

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

// Dataset 1: Paket Wisata (ID 201 - 220)
vector<PaketWisata> paket_wisata = {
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

// Dataset 2: Graf Rute Wisata (Titik 0 - 9)
vector<vector<pair<int, int>>> graf(10);
const int TARIF_KM = 3500;

// Variabel Global Hash Table & Keranjang Booking
unordered_map<int, PaketWisata> hashPaket;
vector<PaketWisata> keranjang;
unordered_map<string, RiwayatBooking> riwayatBooking;
int counterBooking = 1;

// Inisialisasi Graf
void inisialisasiGraf() {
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

// Inisialisasi Hash Table Paket Wisata
void inisialisasiHash() {
    hashPaket.clear();
    for (const auto& p : paket_wisata) {
        hashPaket[p.id] = p;
    }
}

// =========================================================================
// FITUR 1: URUTKAN PAKET WISATA BERDASARKAN KATEGORI DAN HARGA (SORTING)
// =========================================================================

void sortingPaket(const vector<PaketWisata>& paket_wisata, bool reverseHarga = false) {
    vector<PaketWisata> sorted_paket = paket_wisata;

    sort(sorted_paket.begin(), sorted_paket.end(), [reverseHarga](const PaketWisata& a, const PaketWisata& b) {
        if (a.kategori == b.kategori) {
            return reverseHarga ? a.harga > b.harga : a.harga < b.harga;
        }
        return a.kategori < b.kategori;
    });

    cout << "\n--- HASIL SORTING PAKET WISATA ---\n";
    cout << left << setw(5) << "ID" << setw(38) << "Nama" << setw(12) << "Kategori" << "Harga\n";
    cout << string(68, '-') << "\n";
    for (const auto& p : sorted_paket) {
        cout << left << setw(5) << p.id << setw(38) << p.nama << setw(12) << p.kategori << "Rp" << p.harga << "\n";
    }
}

void menuSorting() {
    int opsi;
    cout << "\n--- Fitur 1: Urutkan Paket Wisata (Sorting) ---\n";
    cout << "1. Kategori (A-Z) & Harga Termurah -> Termahal\n";
    cout << "2. Kategori (A-Z) & Harga Termahal -> Termurah\n";
    cout << "Pilih opsi: ";
    cin >> opsi;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid!\n";
        return;
    }

    if (opsi == 1) {
        sortingPaket(paket_wisata, false);
    } else if (opsi == 2) {
        sortingPaket(paket_wisata, true);
    } else {
        cout << "Pilihan tidak tersedia.\n";
    }
}

// =========================================================================
// FITUR 2: PENCARIAN PAKET WISATA BERDASARKAN ID PAKET (HASH TABLE)
// =========================================================================

void cariHashID(int id) {
    cout << "\n--- Pencarian Detail Paket (Hash Table) ---\n";
    auto it = hashPaket.find(id);

    if (it != hashPaket.end()) {
        cout << left << setw(5) << "ID" << setw(38) << "Nama" << setw(12) << "Kategori" << "Harga" << endl;
        cout << string(68, '-') << endl;
        cout << left << setw(5) << it->second.id
             << setw(38) << it->second.nama
             << setw(12) << it->second.kategori
             << "Rp" << it->second.harga << endl;
    } else {
        cout << "[Error] ID Paket " << id << " tidak ditemukan.\n";
    }
}

void menuHashID() {
    int id;
    cout << "\n--- Fitur 2: Pencarian Paket Berdasarkan ID (Hash Table) ---\n";
    cout << "Masukkan ID Paket (201-220): ";
    cin >> id;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid!\n";
        return;
    }

    cariHashID(id);
}

// =========================================================================
// FITUR 3: PENCARIAN PAKET BERDASARKAN NAMA / HARGA (SEARCHING)
// =========================================================================

// 3a: Linear Search nama -> mengandung kata kunci
void linearSearchNama(const vector<PaketWisata>& paket_wisata, string keyword) {
    cout << "\n--- HASIL LINEAR SEARCH NAMA ---\n";
    bool found = false;
    for (const auto& p : paket_wisata) {
        if (p.nama.find(keyword) != string::npos) {
            cout << "ID: " << p.id << " | " << p.nama << " (" << p.kategori << ") | Rp" << p.harga << "\n";
            found = true;
        }
    }
    if (!found) cout << "Tidak ada paket dengan kata kunci tersebut.\n";
}

// 3b: Binary Search nama -> harus persis
void binarySearchNama(const vector<PaketWisata>& paket_wisata, string target) {
    vector<PaketWisata> sorted_nama = paket_wisata;
    sort(sorted_nama.begin(), sorted_nama.end(), [](const PaketWisata& a, const PaketWisata& b) {
        return a.nama < b.nama;
    });

    int left = 0, right = static_cast<int>(sorted_nama.size()) - 1;
    bool found = false;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sorted_nama[mid].nama == target) {
            cout << "\n[Ditemukan via Binary Search] ID: " << sorted_nama[mid].id
                 << " | " << sorted_nama[mid].nama << " - Rp" << sorted_nama[mid].harga << "\n";
            found = true;
            break;
        }
        if (sorted_nama[mid].nama < target) left = mid + 1;
        else right = mid - 1;
    }
    if (!found) cout << "\nNama paket tidak ditemukan (Binary Search butuh nama persis/eksak).\n";
}

// 3c: Cari berdasarkan kisaran harga
void searchHarga(const vector<PaketWisata>& paket_wisata, int minH, int maxH) {
    cout << "\n--- HASIL PENCARIAN KISARAN HARGA ---\n";
    bool found = false;
    for (const auto& p : paket_wisata) {
        if (p.harga >= minH && p.harga <= maxH) {
            cout << "ID: " << p.id << " | " << p.nama << " (" << p.kategori << ") | Rp" << p.harga << "\n";
            found = true;
        }
    }
    if (!found) cout << "Tidak ada paket pada kisaran harga tersebut.\n";
}

void menuSearching() {
    int opsi;
    cout << "\n--- Fitur 3: Pencarian Paket Wisata (Searching) ---\n";
    cout << "1. Cari Nama Destinasi (Linear Search - Kata Kunci)\n";
    cout << "2. Cari Nama Destinasi (Binary Search - Nama Persis)\n";
    cout << "3. Cari Berdasarkan Kisaran Harga\n";
    cout << "Pilih opsi: ";
    cin >> opsi;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (opsi == 1) {
        string keyword;
        cout << "Masukkan kata kunci nama destinasi: ";
        getline(cin, keyword);
        linearSearchNama(paket_wisata, keyword);
    } else if (opsi == 2) {
        string target;
        cout << "Masukkan nama lengkap destinasi (persis): ";
        getline(cin, target);
        binarySearchNama(paket_wisata, target);
    } else if (opsi == 3) {
        int minH, maxH;
        cout << "Harga minimum (Rp): ";
        cin >> minH;
        cout << "Harga maksimum (Rp): ";
        cin >> maxH;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harga tidak valid!\n";
            return;
        }
        searchHarga(paket_wisata, minH, maxH);
    } else {
        cout << "Pilihan tidak tersedia.\n";
    }
}

// =========================================================================
// FITUR 4: MANAJEMEN KERANJANG BOOKING & RIWAYAT PEMESANAN (ARRAY & HASH)
// =========================================================================

void tambahKeranjang(int id) {
    auto it = hashPaket.find(id);
    if (it != hashPaket.end()) {
        keranjang.push_back(it->second);
        cout << "\n[Berhasil] '" << it->second.nama << "' ditambahkan. Total item: " << keranjang.size() << "\n";
    } else {
        cout << "\n[Gagal] ID Paket tidak valid.\n";
    }
}

void hapusKeranjang(int index) {
    if (index >= 0 && index < static_cast<int>(keranjang.size())) {
        string namaHapus = keranjang[index].nama;
        keranjang.erase(keranjang.begin() + index);
        cout << "\n[Berhasil] '" << namaHapus << "' dihapus.\n";
    } else {
        cout << "\n[Gagal] Index tidak valid.\n";
    }
}

void lihatKeranjang() {
    if (keranjang.empty()) {
        cout << "\nKeranjang kosong.\n";
        return;
    }

    cout << "\n--- ISI KERANJANG (ITINERARY) ---\n";
    cout << left << setw(5) << "No" << setw(38) << "Nama Paket" << "Harga" << endl;
    cout << string(58, '-') << endl;

    int totalSementara = 0;
    for (size_t i = 0; i < keranjang.size(); ++i) {
        cout << left << setw(5) << i << setw(38) << keranjang[i].nama << "Rp" << keranjang[i].harga << endl;
        totalSementara += keranjang[i].harga;
    }
    cout << string(58, '-') << endl;
    cout << "Total: Rp" << totalSementara << "\n";
}

void checkout() {
    if (keranjang.empty()) {
        cout << "\n[Gagal] Keranjang kosong.\n";
        return;
    }

    string idB = "B" + to_string(counterBooking++);
    int total = 0;
    for (const auto& p : keranjang) total += p.harga;

    RiwayatBooking rb;
    rb.id_booking = idB;
    rb.paket = keranjang;
    rb.total = total;

    riwayatBooking[idB] = rb;

    cout << "\n========================================\n";
    cout << "          CHECKOUT BERHASIL!            \n";
    cout << "ID Booking : " << idB << endl;
    cout << "Total      : Rp" << total << endl;
    cout << "========================================\n";

    keranjang.clear();
}

void lihatRiwayat(string idB) {
    auto it = riwayatBooking.find(idB);
    if (it != riwayatBooking.end()) {
        cout << "\n--- RIWAYAT BOOKING ---\n";
        cout << "ID: " << it->second.id_booking << " | Total: Rp" << it->second.total << endl;
        for (const auto& p : it->second.paket) {
            cout << "- " << p.nama << " (Rp" << p.harga << ")\n";
        }
    } else {
        cout << "\n[Error] ID Booking '" << idB << "' tidak ditemukan.\n";
    }
}

void menuBookingHash() {
    if (hashPaket.empty()) inisialisasiHash();

    char sub;
    while (true) {
        cout << "\n--- Fitur 4: Manajemen Keranjang Booking & Riwayat ---\n";
        cout << "a. Tambah Paket ke Keranjang\n";
        cout << "b. Hapus Paket dari Keranjang\n";
        cout << "c. Lihat Keranjang (Itinerary)\n";
        cout << "d. Konfirmasi Pemesanan (Checkout)\n";
        cout << "e. Lihat Riwayat Pemesanan (ID Booking)\n";
        cout << "z. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        cin >> sub;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (sub == 'a' || sub == 'A') {
            int id;
            cout << "ID Paket (201-220): ";
            cin >> id;
            tambahKeranjang(id);
        } else if (sub == 'b' || sub == 'B') {
            int idx;
            cout << "Index item (mulai 0): ";
            cin >> idx;
            hapusKeranjang(idx);
        } else if (sub == 'c' || sub == 'C') {
            lihatKeranjang();
        } else if (sub == 'd' || sub == 'D') {
            checkout();
        } else if (sub == 'e' || sub == 'E') {
            string idB;
            cout << "ID Booking (contoh B1): ";
            cin >> idB;
            lihatRiwayat(idB);
        } else if (sub == 'z' || sub == 'Z') {
            break;
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
}

// =========================================================================
// FITUR 5: SIMULASI REKOMENDASI URUTAN KUNJUNGAN WISATA (BFS & DFS)
// =========================================================================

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

// =========================================================================
// FITUR 6: HITUNG RUTE TERPENDEK & BIAYA TRANSPORTASI (SHORTEST PATH)
// =========================================================================

void dijkstra(int tujuan) {
    if (tujuan < 1 || tujuan > 9) {
        cout << "Titik tujuan tidak valid (pilih 1-9).\n";
        return;
    }

    vector<int> dist(10, INT_MAX);
    vector<int> prev(10, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : graf[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    vector<int> rute;
    for (int v = tujuan; v != -1; v = prev[v]) rute.push_back(v);
    reverse(rute.begin(), rute.end());

    cout << "\n--- RUTE TERPENDEK & BIAYA TRANSPORTASI ---\n";
    cout << "Dari   : Titik 0 (Bandara / Terminal Pusat)\n";
    cout << "Tujuan : Titik " << tujuan << "\n";
    cout << "Rute   : ";
    for (size_t i = 0; i < rute.size(); ++i) {
        cout << rute[i];
        if (i + 1 < rute.size()) cout << " -> ";
    }
    cout << "\nJarak total       : " << dist[tujuan] << " km\n";
    cout << "Tarif             : Rp" << TARIF_KM << "/km\n";
    cout << "Estimasi biaya    : Rp" << (long long)dist[tujuan] * TARIF_KM << "\n";
}

void menuShortestPath() {
    int tujuan;
    cout << "\n--- Fitur 6: Rute Terpendek & Biaya Transportasi (Dijkstra) ---\n";
    cout << "Masukkan titik tujuan wisata (1-9): ";
    cin >> tujuan;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid!\n";
        return;
    }

    dijkstra(tujuan);
}

// =========================================================================
// FITUR 7: PERENCANAAN JALUR SHUTTLE BUS WISATA (MINIMUM SPANNING TREE)
// =========================================================================

void mstPrim(const vector<vector<pair<int, int>>>& graf) {
    vector<bool> visited(10, false);
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    int totalBobot = 0;

    visited[0] = true;
    for (const auto& edge : graf[0]) {
        pq.push({edge.second, {0, edge.first}});
    }

    cout << "\n--- JALUR SHUTTLE BUS MINIMUM (MST - ALGORITMA PRIM) ---\n";
    int countEdge = 0;
    while (!pq.empty() && countEdge < 9) {
        int w = pq.top().first;
        int u = pq.top().second.first;
        int v = pq.top().second.second;
        pq.pop();

        if (!visited[v]) {
            visited[v] = true;
            cout << "Rute: Titik " << u << " -> Titik " << v << " (" << w << " km)\n";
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

// =========================================================================
// PROGRAM UTAMA (MAIN)
// =========================================================================

int main() {
    inisialisasiGraf();
    inisialisasiHash();

    int pilihan;
    while (true) {
        cout << "\n======================================================\n";
        cout << "         NUSANTARA TOUR & TRAVEL (VERSI B)            \n";
        cout << "======================================================\n";
        cout << "1. Urutkan Paket Wisata (Kategori & Harga - Sorting)\n";
        cout << "2. Cari Detail Paket Berdasarkan ID (Hash Table)\n";
        cout << "3. Cari Paket Berdasarkan Nama / Harga (Searching)\n";
        cout << "4. Manajemen Keranjang Booking & Riwayat (Array & Hash)\n";
        cout << "5. Simulasi Urutan Kunjungan Wisata (BFS & DFS)\n";
        cout << "6. Hitung Rute Terpendek & Biaya Transportasi (Dijkstra)\n";
        cout << "7. Perencanaan Jalur Shuttle Bus Wisata (MST Prim)\n";
        cout << "0. Keluar\n";
        cout << "======================================================\n";
        cout << "Pilih menu (0-7): ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka!\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                menuSorting();
                break;
            case 2:
                menuHashID();
                break;
            case 3:
                menuSearching();
                break;
            case 4:
                menuBookingHash();
                break;
            case 5:
                menuBFSDFS();
                break;
            case 6:
                menuShortestPath();
                break;
            case 7:
                mstPrim(graf);
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan Nusantara Tour & Travel!\n";
                return 0;
            default:
                cout << "Pilihan tidak valid, silakan pilih 0-7.\n";
                break;
        }
    }

    return 0;
}