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
