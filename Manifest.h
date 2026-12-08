
Baik, selanjutnya saya akan menjelaskan bagian yang saya kerjakan, yaitu Manifest dan Proses Pengiriman.
Pada bagian ini, program digunakan untuk mengelola paket-paket yang akan dikirim oleh kurir. Mulai dari menyimpan paket ke dalam manifest, menghitung total biaya paket, menentukan kota tujuan, sampai memproses pengiriman dan menyimpan riwayat transaksi.
Saya akan menjelaskan terlebih dahulu file Manifest.h, kemudian dilanjutkan dengan bagian coding pada main.cpp.

2. Penjelasan file Manifest.h
Apa itu Manifest?
Manifest adalah tempat untuk menampung daftar paket yang akan dikirim oleh kurir.
Bayangkan kurir memiliki beberapa paket yang harus dikirim. Sebelum berangkat, semua paket tersebut didata terlebih dahulu. Daftar paket itulah yang disebut manifest.

#ifndef MANIFEST_H
#define MANIFEST_H

// Memanggil library string untuk menyimpan teks.
#include <string>

// Memanggil library vector untuk menyimpan kumpulan data.
#include <vector>

// Memanggil file Paket.h karena Manifest membutuhkan data paket.
#include "Paket.h"

using namespace std;

// Class Manifest digunakan untuk menampung dan mengatur paket yang akan dikirim.
class Manifest {
public:
    // Menentukan batas maksimal paket yang bisa ditampung, yaitu 10 paket.
    static const int KAPASITAS = 10;

private:
    // Membuat array untuk menyimpan data paket dengan kapasitas 10.
    Paket isi[KAPASITAS];

    // Menghitung jumlah paket yang sudah masuk ke manifest.
    // Nilai awalnya 0 karena belum ada paket yang dimasukkan.
    int jumlah = 0;

public:
    // Mengambil jumlah paket yang ada di dalam manifest saat ini.
    int size() const { return jumlah; }

    // Mengecek apakah jumlah paket sudah mencapai kapasitas maksimal.
    // Jika sudah 10, hasilnya true. Jika belum, hasilnya false.
    bool penuh() const { return jumlah == KAPASITAS; }

    // Mengecek apakah manifest masih kosong atau belum berisi paket.
    // Jika jumlah paket 0, hasilnya true.
    bool kosong() const { return jumlah == 0; }

    // Mengecek apakah ID paket sudah pernah dimasukkan ke manifest.
    bool sudahAda(int id) const {

        // Memeriksa setiap paket yang sudah tersimpan di dalam array.
        for (int i = 0; i < jumlah; i++)

            // Membandingkan ID paket yang tersimpan dengan ID yang dicari.
            // Jika sama, berarti paket tersebut sudah ada.
            if (isi[i].id == id) return true;

        // Jika sampai akhir tidak ditemukan ID yang sama,
        // berarti paket tersebut belum pernah dimasukkan.
        return false;
    }

    // Fungsi ini digunakan untuk menambahkan paket baru ke manifest.
    bool tambah(const Paket &p) {

        // Mengecek apakah manifest sudah penuh atau ID paket sudah ada.
        // Jika salah satu kondisi terpenuhi, paket tidak bisa ditambahkan.
        if (penuh() || sudahAda(p.id)) return false;

        // Menyimpan paket di posisi array berikutnya.
        // Setelah paket masuk, jumlah paket langsung bertambah 1.
        isi[jumlah++] = p;

        // Mengembalikan true sebagai tanda paket berhasil ditambahkan.
        return true;
    }

    // Fungsi ini digunakan untuk menghapus paket berdasarkan ID.
    bool hapus(int id) {

        // Mencari paket satu per satu dari indeks pertama.
        for (int i = 0; i < jumlah; i++) {

            // Mengecek apakah ID paket sesuai dengan ID yang ingin dihapus.
            if (isi[i].id == id) {

                // Jika ditemukan, paket setelahnya digeser satu posisi ke kiri.
                // Tujuannya supaya tidak ada posisi kosong di tengah array.
                for (int j = i; j < jumlah - 1; j++)
                    isi[j] = isi[j + 1];

                // Mengurangi jumlah paket karena satu paket sudah dihapus.
                jumlah--;

                // Mengembalikan true karena paket berhasil dihapus.
                return true;
            }
        }

        // Jika ID tidak ditemukan, berarti paket gagal dihapus.
        return false;
    }

    // Fungsi untuk mengosongkan manifest setelah paket selesai diproses.
    void kosongkan() {

        // Mengatur jumlah paket menjadi 0 sehingga manifest dianggap kosong.
        jumlah = 0;
    }

    // Mengambil data paket berdasarkan posisi indeksnya di dalam array.
    const Paket &at(int i) const {

        // Mengembalikan data paket pada indeks yang diminta.
        return isi[i];
    }

    // Fungsi untuk menghitung total biaya seluruh paket di manifest.
    long long totalBiaya() const {

        // Menyiapkan variabel untuk menampung hasil total biaya.
        // Nilai awalnya 0.
        long long t = 0;

        // Melakukan perulangan sebanyak jumlah paket yang ada.
        for (int i = 0; i < jumlah; i++)

            // Menambahkan biaya setiap paket ke dalam total biaya.
            t += isi[i].biaya;

        // Mengembalikan hasil penjumlahan seluruh biaya paket.
        return t;
    }

    // Fungsi untuk mengambil semua paket yang ada di dalam manifest.
    vector<Paket> semua() const {

        // Mengubah data paket dari array menjadi vector.
        // Data yang diambil hanya paket yang sudah terisi,
        // bukan seluruh kapasitas array.
        return vector<Paket>(isi, isi + jumlah);
    }
};

// Struct Transaksi digunakan untuk mengelompokkan data pengiriman
// setelah paket diproses dari manifest.
struct Transaksi {

    // Menyimpan kode transaksi, contohnya TRX-001.
    string idTransaksi;

    // Menyimpan daftar paket yang ikut dalam transaksi pengiriman.
    vector<Paket> daftarPaket;

    // Menyimpan nomor atau indeks kota tujuan pengiriman.
    int tujuan;

    // Menyimpan jarak perjalanan menuju kota tujuan dalam kilometer.
    int jarakKm;

    // Menyimpan jalur atau rute yang dilewati saat pengiriman.
    string rute;

    // Menyimpan total biaya dari seluruh paket.
    long long biayaPaket;

    // Menyimpan ongkos pengiriman berdasarkan jarak perjalanan.
    long long ongkosRute;

    // Menyimpan total pembayaran, yaitu biaya paket ditambah ongkos rute.
    long long total;
};


Setelah menjelaskan class
 Manifest yang berfungsi untuk
  menampung paket, selanjutnya
   saya akan menjelaskan bagaimana
    Manifest ini digunakan di d
    alam program utama atau 
    main.cpp, mulai dari 
    menampilkan paket, 
    memproses pengiriman, 
    hingga menyimpan data transaksi."


















#ifndef MANIFEST_H
#define MANIFEST_H

#include <string>
#include <vector>
#include "Paket.h"
using namespace std;

// Class Manifest ini digunakan untuk menyimpan dan mengatur paket yang mau dikirim.
class Manifest {
public:
    // Batas maksimal paket yang bisa dimasukkan adalah 10.
    static const int KAPASITAS = 10;

private:
    // Array untuk menampung data paket.
    Paket isi[KAPASITAS];

    // Menghitung jumlah paket yang sudah dimasukkan.
    // Awalnya masih 0 karena belum ada paket.
    int jumlah = 0;

public:
    // Mengambil jumlah paket yang ada sekarang.
    int size() const { return jumlah; }

    // Mengecek apakah jumlah paket sudah mencapai 10.
    bool penuh() const { return jumlah == KAPASITAS; }

    // Mengecek apakah manifest belum berisi paket.
    bool kosong() const { return jumlah == 0; }

    // Mengecek apakah ID paket sudah pernah dimasukkan.
    bool sudahAda(int id) const {
        for (int i = 0; i < jumlah; i++)
            // Kalau ID-nya sama, berarti paket sudah ada.
            if (isi[i].id == id) return true;

        // Kalau tidak ditemukan, berarti paket belum ada.
        return false;
    }

    // Fungsi untuk memasukkan paket ke dalam manifest.
    bool tambah(const Paket &p) {

        // Kalau manifest penuh atau ID sudah ada, paket tidak bisa ditambahkan.
        if (penuh() || sudahAda(p.id)) return false;

        // Menyimpan paket di posisi berikutnya, lalu jumlahnya bertambah 1.
        isi[jumlah++] = p;

        // Mengembalikan true kalau paket berhasil ditambahkan.
        return true;
    }

    // Fungsi untuk menghapus paket berdasarkan ID.
    bool hapus(int id) {
        for (int i = 0; i < jumlah; i++) {

            // Mencari paket yang ID-nya sesuai dengan yang mau dihapus.
            if (isi[i].id == id) {

                // Setelah ditemukan, data di belakangnya digeser ke kiri.
                // Tujuannya supaya tidak ada posisi kosong di tengah array.
                for (int j = i; j < jumlah - 1; j++)
                    isi[j] = isi[j + 1];

                // Jumlah paket dikurangi 1 karena ada yang dihapus.
                jumlah--;

                // Berarti paket berhasil dihapus.
                return true;
            }
        }

        // Kalau ID tidak ditemukan, berarti paket gagal dihapus.
        return false;
    }

    // Mengosongkan manifest dengan mengatur jumlah paket menjadi 0.
    void kosongkan() { jumlah = 0; }

    // Mengambil data paket berdasarkan posisi indeksnya.
    const Paket &at(int i) const { return isi[i]; }

    // Menghitung total biaya dari semua paket yang ada di manifest.
    long long totalBiaya() const {
        long long t = 0;

        // Biaya setiap paket dijumlahkan sampai semua paket selesai dihitung.
        for (int i = 0; i < jumlah; i++)
            t += isi[i].biaya;

        // Mengembalikan hasil total biaya.
        return t;
    }

    // Mengambil semua paket yang ada untuk digunakan di bagian lain program.
    vector<Paket> semua() const {
        return vector<Paket>(isi, isi + jumlah);
    }
};

// Struct ini digunakan untuk menyimpan semua informasi transaksi pengiriman.
struct Transaksi {
    string idTransaksi;       // Menyimpan ID transaksi.
    vector<Paket> daftarPaket; // Menyimpan paket yang akan dikirim.
    int tujuan;                // Menyimpan nomor kota tujuan.
    int jarakKm;               // Menyimpan jarak pengiriman.
    string rute;               // Menyimpan jalur yang dilewati.
    long long biayaPaket;      // Menyimpan total biaya paket.
    long long ongkosRute;      // Menyimpan biaya berdasarkan jarak.
    long long total;           // Menyimpan total semua pembayaran.
};

#endif
Setelah menjelaskan class
 Manifest yang berfungsi untuk
  menampung paket, selanjutnya
   saya akan menjelaskan bagaimana
    Manifest ini digunakan di d
    alam program utama atau 
    main.cpp, mulai dari 
    menampilkan paket, 
    memproses pengiriman, 
    hingga menyimpan data transaksi."






#ifndef MANIFEST_H
#define MANIFEST_H
#include <string>
#include <vector>
#include "Paket.h"
using namespace std;

class Manifest {
public:
    static const int KAPASITAS = 10;
private:
    Paket isi[KAPASITAS];
    int jumlah = 0;
public:
    int size() const { return jumlah; }
    bool penuh() const { return jumlah == KAPASITAS; }
    bool kosong() const { return jumlah == 0; }

    bool sudahAda(int id) const {
        for (int i = 0; i < jumlah; i++) if (isi[i].id == id) return true;
        return false;
    }
    bool tambah(const Paket &p) {
        if (penuh() || sudahAda(p.id)) return false;
        isi[jumlah++] = p;
        return true;
    }
    bool hapus(int id) {
        for (int i = 0; i < jumlah; i++) {
            if (isi[i].id == id) {
                for (int j = i; j < jumlah - 1; j++) isi[j] = isi[j + 1];
                jumlah--;
                return true;
            }
        }
        return false;
    }
    void kosongkan() { jumlah = 0; }
    const Paket &at(int i) const { return isi[i]; }
    long long totalBiaya() const {
        long long t = 0;
        for (int i = 0; i < jumlah; i++) t += isi[i].biaya;
        return t;
    }
    vector<Paket> semua() const { return vector<Paket>(isi, isi + jumlah); }
};

struct Transaksi {
    string idTransaksi;
    vector<Paket> daftarPaket;
    int tujuan;
    int jarakKm;
    string rute;
    long long biayaPaket;
    long long ongkosRute;
    long long total;
};
#endif