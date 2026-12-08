#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include "Paket.h"
#include "HashTable.h"
#include "Sorting.h"
#include "Searching.h"
#include "Manifest.h"
#include "Graph.h"
using namespace std;

const long long TARIF_PER_KM = 4000;
const int JUMLAH_KOTA = 10;
const string NAMA_KOTA[JUMLAH_KOTA] = {
    "Gudang Pusat", "Cabang 1", "Cabang 2", "Cabang 3", "Cabang 4",
    "Cabang 5", "Cabang 6", "Cabang 7", "Cabang 8", "Cabang 9"
};

vector<Paket> daftarPaket;
HashTable<Paket> hashPaket(31);
HashTable<Transaksi> hashTransaksi(31);
vector<string> urutanTransaksi;
Manifest manifest;
Graph graf(JUMLAH_KOTA);
int counterTransaksi = 0;

string bacaBaris(const string &prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput selesai. Keluar.\n"; exit(0); }
    return s;
}

int bacaInt(const string &prompt, int minV, int maxV) {
    while (true) {
        string s = bacaBaris(prompt);
        stringstream ss(s);
        int x; char sisa;
        if ((ss >> x) && !(ss >> sisa) && x >= minV && x <= maxV) return x;
        cout << "  [!] Input tidak valid. Masukkan angka " << minV << " - " << maxV << ".\n";
    }
}
long long bacaLL(const string &prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        stringstream ss(s);
        long long x; char sisa;
        if ((ss >> x) && !(ss >> sisa) && x >= 0) return x;
        cout << "  [!] Masukkan angka bulat >= 0.\n";
    }
}

void garis(char c = '-', int n = 82) { cout << string(n, c) << "\n"; }

void judul(const string &t) {
    cout << "\n"; garis('=');
    cout << "  " << t << "\n";
    garis('=');
}

void tampilTabel(const vector<Paket> &data) {
    if (data.empty()) { cout << "  (Tidak ada data)\n"; return; }
    garis();
    cout << left << setw(6) << "ID" << setw(32) << "Nama Barang"
         << setw(14) << "Kategori" << right << setw(16) << "Biaya Dasar" << "\n";
    garis();
    for (const Paket &p : data) {
        cout << left << setw(6) << p.id << setw(32) << p.nama
             << setw(14) << p.kategori << right << setw(16) << formatRupiah(p.biaya) << "\n";
    }
    garis();
    cout << "  Total: " << data.size() << " paket\n";
}

void tampilJalur(const vector<int> &jalur) {
    for (size_t i = 0; i < jalur.size(); i++) {
        cout << jalur[i];
        if (i + 1 < jalur.size()) cout << " -> ";
    }
}

string jalurKeString(const vector<int> &jalur) {
    string s;
    for (size_t i = 0; i < jalur.size(); i++) {
        s += to_string(jalur[i]);
        if (i + 1 < jalur.size()) s += " -> ";
    }
    return s;
}

void inisialisasiData() {
    daftarPaket = muatDataPaket();
    for (const Paket &p : daftarPaket) hashPaket.insert(to_string(p.id), p);

    int e[][3] = {
        {0,1,4},{0,2,6},{0,3,5},{1,4,7},{1,5,3},{2,3,2},{2,6,8},{3,5,6},
        {3,6,4},{4,7,5},{4,8,9},{5,7,4},{5,9,10},{6,9,3},{7,8,2},{8,9,6}
    };
    for (auto &x : e) graf.tambahEdge(x[0], x[1], x[2]);
    graf.urutkanTetangga();
}


void menuSorting() {
    judul("1. URUTKAN DAFTAR PAKET");
    cout << "  1. Kategori (A-Z), lalu biaya termurah -> termahal\n"
         << "  2. Kategori (A-Z), lalu biaya termahal -> termurah\n"
         << "  3. Biaya termurah -> termahal (semua kategori)\n"
         << "  4. Biaya termahal -> termurah (semua kategori)\n"
         << "  0. Kembali\n";
    int pil = bacaInt("Pilih: ", 0, 4);
    if (pil == 0) return;

    vector<Paket> salinan = daftarPaket;
    switch (pil) {
        case 1: mergeSort(salinan, [](const Paket &a, const Paket &b) {
                    if (a.kategori != b.kategori) return a.kategori < b.kategori;
                    return a.biaya < b.biaya; }); break;
        case 2: mergeSort(salinan, [](const Paket &a, const Paket &b) {
                    if (a.kategori != b.kategori) return a.kategori < b.kategori;
                    return a.biaya > b.biaya; }); break;
        case 3: mergeSort(salinan, [](const Paket &a, const Paket &b) { return a.biaya < b.biaya; }); break;
        case 4: mergeSort(salinan, [](const Paket &a, const Paket &b) { return a.biaya > b.biaya; }); break;
    }
    tampilTabel(salinan);
}

void menuCariID() {
    judul("2. CARI PAKET BERDASARKAN ID (HASH TABLE)");
    int id = bacaInt("Masukkan ID Paket (mis. 101): ", 0, 999999);
    string key = to_string(id);
    Paket *p = hashPaket.find(key);
    if (!p) { cout << "  Paket dengan ID " << id << " tidak ditemukan.\n"; return; }
    cout << "\n  Paket ditemukan (bucket #" << hashPaket.bucketIndex(key) << ")\n";
    garis();
    cout << "  ID          : " << p->id << "\n"
         << "  Nama Barang : " << p->nama << "\n"
         << "  Kategori    : " << p->kategori << "\n"
         << "  Biaya Dasar : " << formatRupiah(p->biaya) << "\n";
    garis();
}

void menuSearching() {
    judul("3. CARI PAKET (NAMA / KATEGORI / RENTANG BIAYA)");
    cout << "  1. Cari nama barang   (Linear Search)\n"
         << "  2. Cari kategori      (Linear Search)\n"
         << "  3. Cari rentang biaya (Binary Search)\n"
         << "  0. Kembali\n";
    int pil = bacaInt("Pilih: ", 0, 3);
    if (pil == 0) return;

    if (pil == 1) {
        string kw = bacaBaris("Kata kunci nama barang: ");
        tampilTabel(linearSearchNama(daftarPaket, kw));
    } else if (pil == 2) {
        string kw = bacaBaris("Kategori (Elektronik/Dokumen/Pakaian/Makanan): ");
        tampilTabel(linearSearchKategori(daftarPaket, kw));
    } else {
        long long mn = bacaLL("Biaya minimum (Rp): ");
        long long mx = bacaLL("Biaya maksimum (Rp): ");
        if (mn > mx) swap(mn, mx);
        vector<Paket> terurut = daftarPaket;
        mergeSort(terurut, [](const Paket &a, const Paket &b) { return a.biaya < b.biaya; });
        cout << "\n  (Data diurutkan berdasarkan biaya, lalu Binary Search dijalankan)\n";
        tampilTabel(binarySearchRentang(terurut, mn, mx));
    }
}
void tampilManifest() {
    judul("MANIFEST / MUATAN KURIR");
    if (manifest.kosong()) { cout << "  Manifest masih kosong.\n"; return; }
    tampilTabel(manifest.semua());
    cout << "  Kapasitas: " << manifest.size() << "/" << Manifest::KAPASITAS
         << "   Total biaya dasar: " << formatRupiah(manifest.totalBiaya()) << "\n";
}

void tampilTransaksi(const Transaksi &t) {
    garis('=');
    cout << "  DETAIL TRANSAKSI " << t.idTransaksi << "\n";
    garis('=');
    cout << "  Tujuan        : Titik " << t.tujuan << " (" << NAMA_KOTA[t.tujuan] << ")\n"
         << "  Rute          : " << t.rute << "\n"
         << "  Jarak         : " << t.jarakKm << " km\n";
    tampilTabel(t.daftarPaket);
    cout << "  Biaya paket   : " << formatRupiah(t.biayaPaket) << "\n"
         << "  Ongkos rute   : " << formatRupiah(t.ongkosRute) << "  (" << t.jarakKm << " km x "
         << formatRupiah(TARIF_PER_KM) << ")\n"
         << "  TOTAL BAYAR   : " << formatRupiah(t.total) << "\n";
    garis('=');
}

void prosesPengiriman() {
    if (manifest.kosong()) { cout << "  [!] Manifest kosong, tambahkan paket dulu.\n"; return; }
    cout << "  Kota tujuan (0-9):\n";
    for (int i = 1; i < JUMLAH_KOTA; i++) cout << "    " << i << " = " << NAMA_KOTA[i] << "\n";
    int tujuan = bacaInt("Pilih kota tujuan (1-9): ", 1, 9);

    vector<int> dist, parent;
    graf.dijkstra(0, dist, parent);
    vector<int> jalur = Graph::bangunJalur(parent, tujuan);

    Transaksi t;
    char buf[16];
    snprintf(buf, sizeof(buf), "TRX-%03d", ++counterTransaksi);
    t.idTransaksi = buf;
    t.daftarPaket = manifest.semua();
    t.tujuan = tujuan;
    t.jarakKm = dist[tujuan];
    t.rute = jalurKeString(jalur);
    t.biayaPaket = manifest.totalBiaya();
    t.ongkosRute = (long long)dist[tujuan] * TARIF_PER_KM;
    t.total = t.biayaPaket + t.ongkosRute;

    hashTransaksi.insert(t.idTransaksi, t);
    urutanTransaksi.push_back(t.idTransaksi);
    manifest.kosongkan();

    cout << "\n  Pengiriman berhasil diproses!\n";
    tampilTransaksi(t);
}

void menuManifest() {
    while (true) {
        judul("4. MANIFEST KURIR & RIWAYAT TRANSAKSI");
        cout << "  1. Lihat daftar semua paket\n"
             << "  2. Tambah paket ke manifest (by ID)\n"
             << "  3. Hapus paket dari manifest (by ID)\n"
             << "  4. Lihat manifest\n"
             << "  5. Proses pengiriman\n"
             << "  6. Lihat riwayat by ID Transaksi\n"
             << "  7. Lihat semua ID transaksi\n"
             << "  0. Kembali\n";
        int pil = bacaInt("Pilih: ", 0, 7);
        if (pil == 0) return;

        if (pil == 1) {
            tampilTabel(daftarPaket);
        } else if (pil == 2) {
            int id = bacaInt("ID Paket: ", 0, 999999);
            Paket *p = hashPaket.find(to_string(id));
            if (!p) cout << "  [!] Paket tidak ditemukan.\n";
            else if (manifest.sudahAda(id)) cout << "  [!] Paket sudah ada di manifest.\n";
            else if (manifest.penuh()) cout << "  [!] Manifest penuh (maks " << Manifest::KAPASITAS << " paket).\n";
            else { manifest.tambah(*p); cout << "  Paket " << id << " (" << p->nama << ") ditambahkan.\n"; }
        } else if (pil == 3) {
            if (manifest.kosong()) { cout << "  Manifest kosong.\n"; continue; }
            int id = bacaInt("ID Paket yang dihapus: ", 0, 999999);
            if (manifest.hapus(id)) cout << "  Paket " << id << " dihapus dari manifest.\n";
            else cout << "  [!] Paket tidak ada di manifest.\n";
        } else if (pil == 4) {
            tampilManifest();
        } else if (pil == 5) {
            prosesPengiriman();
        } else if (pil == 6) {
            string id = bacaBaris("ID Transaksi (mis. TRX-001): ");
            for (char &c : id) c = (char)toupper((unsigned char)c);
            Transaksi *t = hashTransaksi.find(id);
            if (t) tampilTransaksi(*t);
            else cout << "  [!] Transaksi " << id << " tidak ditemukan.\n";
        } else if (pil == 7) {
            if (urutanTransaksi.empty()) cout << "  Belum ada transaksi.\n";
            else for (const string &id : urutanTransaksi) {
                Transaksi *t = hashTransaksi.find(id);
                cout << "  " << id << "  -> Titik " << t->tujuan << ", " << t->daftarPaket.size()
                     << " paket, total " << formatRupiah(t->total) << "\n";
            }
        }
    }
}

void menuTraversal() {
    judul("5. SIMULASI PENELUSURAN JARINGAN CABANG");
    vector<int> level;
    vector<int> b = graf.bfs(0, level);
    vector<int> d = graf.dfs(0);

    cout << "  Aturan: tetangga dikunjungi berurutan dari nomor simpul terkecil.\n\n";
    cout << "  BFS (jangkauan terdekat per tahap):\n    ";
    tampilJalur(b);
    cout << "\n";
    int maxLvl = 0;
    for (int x : level) maxLvl = max(maxLvl, x);
    for (int l = 0; l <= maxLvl; l++) {
        cout << "    Tahap " << l << ": ";
        for (int v : b) if (level[v] == l) cout << v << " ";
        cout << "\n";
    }
    cout << "\n  DFS (penelusuran jalur mendalam):\n    ";
    tampilJalur(d);
    cout << "\n";
}

void menuShortestPath() {
    judul("6. RUTE TERPENDEK & ONGKOS KIRIM (DIJKSTRA)");
    int tujuan = bacaInt("Kota tujuan (1-9): ", 1, 9);
    vector<int> dist, parent;
    graf.dijkstra(0, dist, parent);
    vector<int> jalur = Graph::bangunJalur(parent, tujuan);
    cout << "\n  Dari   : Titik 0 (" << NAMA_KOTA[0] << ")\n"
         << "  Tujuan : Titik " << tujuan << " (" << NAMA_KOTA[tujuan] << ")\n"
         << "  Rute   : "; tampilJalur(jalur);
    cout << "\n  Jarak  : " << dist[tujuan] << " km\n"
         << "  Ongkos : " << dist[tujuan] << " km x " << formatRupiah(TARIF_PER_KM)
         << " = " << formatRupiah((long long)dist[tujuan] * TARIF_PER_KM) << "\n";

    string lagi = bacaBaris("\nTampilkan tabel ke semua kota? (y/n): ");
    if (!lagi.empty() && (lagi[0] == 'y' || lagi[0] == 'Y')) {
        garis();
        cout << left << setw(8) << "Tujuan" << setw(8) << "Jarak" << setw(26) << "Rute"
             << right << setw(14) << "Ongkos" << "\n";
        garis();
        for (int i = 1; i < JUMLAH_KOTA; i++) {
            cout << left << setw(8) << i << setw(8) << (to_string(dist[i]) + " km")
                 << setw(26) << jalurKeString(Graph::bangunJalur(parent, i))
                 << right << setw(14) << formatRupiah((long long)dist[i] * TARIF_PER_KM) << "\n";
        }
        garis();
    }
}

void menuMST() {
    judul("7. JALUR DISTRIBUSI UTAMA (MINIMUM SPANNING TREE - KRUSKAL)");
    int total = 0;
    vector<Edge> mst = graf.kruskal(total);
    garis();
    cout << left << setw(6) << "No" << setw(18) << "Jalur" << right << setw(10) << "Jarak" << "\n";
    garis();
    int no = 1;
    for (const Edge &e : mst) {
        cout << left << setw(6) << no++ << setw(18) << (to_string(e.u) + " - " + to_string(e.v))
             << right << setw(7) << e.w << " km\n";
    }
    garis();
    cout << "  Jumlah jalur       : " << mst.size() << " (menghubungkan " << JUMLAH_KOTA << " kota)\n"
         << "  Total jarak minimum: " << total << " km\n"
         << "  Biaya operasional  : " << total << " km x " << formatRupiah(TARIF_PER_KM)
         << " = " << formatRupiah((long long)total * TARIF_PER_KM) << "\n";
}

int main() {
    inisialisasiData();
    while (true) {
        cout << "\n";
        garis('=');
        cout << "         FASTTRACK LOGISTICS - SISTEM LOGISTIK & EKSPEDISI\n";
        garis('=');
        cout << "  1. Urutkan daftar paket            (Sorting)\n"
             << "  2. Cari paket berdasarkan ID       (Hash Table)\n"
             << "  3. Cari nama / kategori / biaya    (Searching)\n"
             << "  4. Manifest & riwayat transaksi    (Array & Hash)\n"
             << "  5. Penelusuran jaringan cabang     (BFS & DFS)\n"
             << "  6. Rute terpendek & ongkos kirim   (Dijkstra)\n"
             << "  7. Jalur distribusi utama          (MST)\n"
             << "  0. Keluar\n";
        garis();
        int pil = bacaInt("Pilih menu: ", 0, 7);
        switch (pil) {
            case 1: menuSorting(); break;
            case 2: menuCariID(); break;
            case 3: menuSearching(); break;
            case 4: menuManifest(); break;
            case 5: menuTraversal(); break;
            case 6: menuShortestPath(); break;
            case 7: menuMST(); break;
            case 0: cout << "\nTerima kasih telah menggunakan FastTrack Logistics!\n"; return 0;
        }
    }
}
