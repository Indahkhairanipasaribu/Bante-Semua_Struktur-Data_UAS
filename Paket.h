#ifndef PAKET_H
#define PAKET_H
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    long long biaya;
};

inline vector<Paket> muatDataPaket() {
    return {
        {101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
        {102, "Monitor LED 24 Inch", "Elektronik", 65000},
        {103, "Keyboard Mechanical", "Elektronik", 25000},
        {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
        {105, "Printer Inkjet", "Elektronik", 75000},
        {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
        {107, "Ijazah & Transkrip", "Dokumen", 18000},
        {108, "Sertifikat Tanah", "Dokumen", 22000},
        {109, "Buku Katalog Produk", "Dokumen", 12000},
        {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
        {111, "Jaket Denim Tebal", "Pakaian", 28000},
        {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
        {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
        {114, "Tas Ransel Gunung", "Pakaian", 40000},
        {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000},
        {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
        {117, "Kue Kering Lebaran", "Makanan", 30000},
        {118, "Madu Hutan Murni", "Makanan", 26000},
        {119, "Keripik Pisang Cokelat", "Makanan", 14000},
        {120, "Rendang Kemasan Vakum", "Makanan", 28000}
    };
}

inline string keLower(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// Format angka ke "Rp 45.000"
inline string formatRupiah(long long n) {
    string s = to_string(n), hasil;
    int count = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        hasil += s[i];
        if (++count % 3 == 0 && i != 0) hasil += '.';
    }
    reverse(hasil.begin(), hasil.end());
    return "Rp " + hasil;
}
#endif
