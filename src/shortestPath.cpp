// 6. Hitung Rute Terpendek & Biaya Transportasi (Materi: Shortest Path)
void dijkstra(int tujuan) {
    // Validasi titik tujuan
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

    // Menyusun rute dari tujuan kembali ke titik 0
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