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
