# UAS-StrukturData_Hengkertzy

### Nama Kelompok: Hengkertzy

### Nama Anggota Kelompok: 
1. Debora Graselia Pasaribu (251401010)
2. Jhon Piter Situmorang (251401052)
3. Humika Richardo Immanuel Habeahan (251401073)
4. Montela Beril Saragih (251401091)
5. Daniel Sinurat (251401121)

### Deskripsi Program:
Nusantara Tour & Travel adalah aplikasi berbasis terminal (command-line interface) yang dikembangkan menggunakan bahasa pemrograman C++. Aplikasi ini dirancang untuk membantu wisatawan maupun admin agen perjalanan dalam mengelola katalog paket wisata, menyusun rencana perjalanan (itinerary), memproses pemesanan, serta merencanakan rute transportasi dan operasional shuttle bus antardestinasi secara efisien.

### Fitur Utama dan Implementasi Struktur Data
1. Pengurutan Paket Wisata (Sorting): Mengurutkan daftar 20 paket wisata (ID 201–220) berdasarkan kategori (Alam, Kuliner, Sejarah, Hiburan) secara alfabetis (A–Z) dan harga tiket (termurah ke termahal maupun sebaliknya) menggunakan std::sort dengan custom comparator.
2. Pencarian Cepat Berdasarkan ID Paket (Hash Table): Menyimpan dan memetakan seluruh data paket wisata berdasarkan ID Paket sehingga detail paket dapat diakses secara instan.
3. Pencarian Paket Wisata (Linear Search & Binary Search): Mendukung pencarian destinasi berdasarkan kata kunci nama (Linear Search), pencarian nama destinasi secara eksak (Binary Search pada data terurut), serta penyaringan paket berdasarkan rentang harga.
4. Manajemen Keranjang Booking & Riwayat Pemesanan (Array/Vector & Hash Table): Memungkinkan pengguna menambahkan atau menghapus paket wisata ke daftar itinerary (std::vector), melakukan checkout untuk menghasilkan ID Booking unik (B1, B2, dst.), serta melacak detail riwayat transaksi melalui std::unordered_map.
5. Simulasi Urutan Kunjungan Wisata (Graph Traversal — BFS & DFS): Menelusuri jaringan 10 titik destinasi wisata (Titik 0–9) mulai dari Bandara / Terminal Pusat (Titik 0) menggunakan Breadth-First Search (std::queue) berdasarkan jangkauan terdekat dan Depth-First Search (rekursif) untuk eksplorasi jalur mendalam.
6. Perhitungan Rute Terpendek & Biaya Transportasi (Shortest Path — Algoritma Dijkstra): Menentukan jalur terpendek dari Titik 0 menuju titik wisata tujuan (1–9) menggunakan priority queue (min-heap), lengkap dengan total jarak tempuh (km) dan estimasi biaya transportasi dengan tarif Rp3.500/km.
7. Perencanaan Jalur Shuttle Bus Minimum (Minimum Spanning Tree — Algoritma Prim): Merancang jaringan rute shuttle bus keliling yang menghubungkan seluruh titik wisata (0–9) dengan total jarak tempuh seminimal mungkin menggunakan priority queue.

### Link Presentasi Youtube: 
https://youtu.be/W9jxuH2TSHg?si=7F3cYZnbP2oZEgB5
