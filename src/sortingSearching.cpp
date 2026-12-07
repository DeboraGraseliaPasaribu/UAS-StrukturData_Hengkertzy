#include "common.h"


// MATERI 1 & 3: SORTING & SEARCHING - Paket Wisata
// Catatan: struct PaketWisata harus sudah dideklarasikan (ikuti kesepakatan dengan ketua).

// FITUR 1: Urutkan paket berdasarkan Kategori (A-Z), lalu Harga
void sortingPaket(const vector<PaketWisata>& paket_wisata, bool reverseHarga = false) {
    vector<PaketWisata> sorted_paket = paket_wisata;

    sort(sorted_paket.begin(), sorted_paket.end(), [reverseHarga](const PaketWisata& a, const PaketWisata& b) {
        if (a.kategori == b.kategori) {
            return reverseHarga ? a.harga > b.harga : a.harga < b.harga;
        }
        return a.kategori < b.kategori;
    });

    cout << "\n--- HASIL SORTING ---\n";
    cout << left << setw(5) << "ID" << setw(35) << "Nama" << setw(12) << "Kategori" << "Harga\n";
    cout << string(65, '-') << "\n";
    for (const auto& p : sorted_paket) {
        cout << left << setw(5) << p.id << setw(35) << p.nama << setw(12) << p.kategori << "Rp" << p.harga << "\n";
    }
}

// FITUR 3a: Linear Search nama (mengandung kata kunci)
void linearSearchNama(const vector<PaketWisata>& paket_wisata, string keyword) {
    cout << "\n--- HASIL LINEAR SEARCH NAMA ---\n";
    bool found = false;
    for (const auto& p : paket_wisata) {
        if (p.nama.find(keyword) != string::npos) {
            cout << "ID: " << p.id << " | " << p.nama << " | Rp" << p.harga << "\n";
            found = true;
        }
    }
    if (!found) cout << "Tidak ada paket dengan kata kunci tersebut.\n";
}

// FITUR 3b: Binary Search nama (harus persis)
void binarySearchNama(const vector<PaketWisata>& paket_wisata, string target) {
    // Binary search membutuhkan data terurut berdasarkan nama
    vector<PaketWisata> sorted_nama = paket_wisata;
    sort(sorted_nama.begin(), sorted_nama.end(), [](const PaketWisata& a, const PaketWisata& b) {
        return a.nama < b.nama;
    });

    int left = 0, right = sorted_nama.size() - 1;
    bool found = false;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sorted_nama[mid].nama == target) {
            cout << "\n[Ditemukan via Binary Search] " << sorted_nama[mid].nama << " - Rp" << sorted_nama[mid].harga << "\n";
            found = true;
            break;
        }
        if (sorted_nama[mid].nama < target) left = mid + 1;
        else right = mid - 1;
    }
    if (!found) cout << "\nNama paket tidak ditemukan (Binary Search butuh nama persis/eksak).\n";
}

// FITUR 3c: Cari berdasarkan kisaran harga
void searchHarga(const vector<PaketWisata>& paket_wisata, int minH, int maxH) {
    cout << "\n--- HASIL PENCARIAN KISARAN HARGA ---\n";
    for (const auto& p : paket_wisata) {
        if (p.harga >= minH && p.harga <= maxH) {
            cout << "ID: " << p.id << " | " << p.nama << " | Rp" << p.harga << "\n";
        }
    }
}