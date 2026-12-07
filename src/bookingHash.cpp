#include "common.h"

unordered_map<int, PaketWisata> hashPaket;
vector<PaketWisata> keranjang;
unordered_map<string, RiwayatBooking> riwayatBooking;
int counterBooking = 1;

void inisialisasiHash() {
    for (const auto& p : paket_wisata) {
        hashPaket[p.id] = p;
    }
}

void cariHashID(int id) {
    cout << "\n--- Pencarian Detail Paket (Hash Table) ---\n";
    auto it = hashPaket.find(id);
    
    if (it != hashPaket.end()) {
        cout << left << setw(5) << "ID" << setw(35) << "Nama" << setw(12) << "Kategori" << "Harga" << endl;
        cout << string(65, '-') << endl;
        cout << left << setw(5) << it->second.id 
             << setw(35) << it->second.nama 
             << setw(12) << it->second.kategori 
             << "Rp" << it->second.harga << endl;
    } else {
        cout << "[Error] ID Paket " << id << " tidak ditemukan.\n";
    }
}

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
    
    cout << "\n--- ISI KERANJANG ---\n";
    cout << left << setw(5) << "No" << setw(35) << "Nama Paket" << "Harga" << endl;
    cout << string(55, '-') << endl;
    
    int totalSementara = 0;
    for (size_t i = 0; i < keranjang.size(); ++i) {
        cout << left << setw(5) << i << setw(35) << keranjang[i].nama << "Rp" << keranjang[i].harga << endl;
        totalSementara += keranjang[i].harga;
    }
    cout << string(55, '-') << endl;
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
    cout << "       CHECKOUT BERHASIL!       \n";
    cout << "ID Booking: " << idB << endl;
    cout << "Total: Rp" << total << endl;
    cout << "========================================\n";
    
    keranjang.clear();
}

void lihatRiwayat(string idB) {
    auto it = riwayatBooking.find(idB);
    if (it != riwayatBooking.end()) {
        cout << "\n--- RIWAYAT BOOKING ---\n";
        cout << "ID: " << it->second.id_booking << " | Total: Rp" << it->second.total << endl;
        for (const auto& p : it->second.paket) {
            cout << "- " << p.nama << "\n";
        }
    } else {
        cout << "\n[Error] ID Booking '" << idB << "' tidak ditemukan.\n";
    }
}

void menuBookingHash() {
    if (hashPaket.empty()) inisialisasiHash();

    char sub;
    while (true) {
        cout << "\n--- Menu Booking & Hash ---\n";
        cout << "a. Cari Paket (ID)\nb. Tambah Keranjang\nc. Hapus Keranjang\n";
        cout << "d. Lihat Keranjang\ne. Checkout\nf. Lihat Riwayat\nz. Kembali\nPilih: ";
        cin >> sub;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (sub == 'a') {
            int id; cout << "ID Paket: "; cin >> id; cariHashID(id);
        } else if (sub == 'b') {
            int id; cout << "ID Paket: "; cin >> id; tambahKeranjang(id);
        } else if (sub == 'c') {
            int idx; cout << "Index (mulai 0): "; cin >> idx; hapusKeranjang(idx);
        } else if (sub == 'd') {
            lihatKeranjang();
        } else if (sub == 'e') {
            checkout();
        } else if (sub == 'f') {
            string idB; cout << "ID Booking: "; cin >> idB; lihatRiwayat(idB);
        } else if (sub == 'z' || sub == 'Z') {
            break;
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
}