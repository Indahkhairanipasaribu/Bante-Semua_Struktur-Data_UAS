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

