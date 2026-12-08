#ifndef SEARCHING_H
#define SEARCHING_H
#include <vector>
#include <string>
#include "Paket.h"
using namespace std;

inline vector<Paket> linearSearchNama(const vector<Paket> &data, const string &keyword) {
    vector<Paket> hasil;
    string kw = keLower(keyword);
    for (const Paket &p : data)
        if (keLower(p.nama).find(kw) != string::npos) hasil.push_back(p);
    return hasil;
}

inline vector<Paket> linearSearchKategori(const vector<Paket> &data, const string &kategori) {
    vector<Paket> hasil;
    string kw = keLower(kategori);
    for (const Paket &p : data)
        if (keLower(p.kategori) == kw) hasil.push_back(p);
    return hasil;
}

inline int lowerBound(const vector<Paket> &a, long long x) {
    int lo = 0, hi = (int)a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid].biaya < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

inline int upperBound(const vector<Paket> &a, long long x) {
    int lo = 0, hi = (int)a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid].biaya <= x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

inline vector<Paket> binarySearchRentang(const vector<Paket> &terurutNaik, long long minB, long long maxB) {
    int l = lowerBound(terurutNaik, minB);
    int r = upperBound(terurutNaik, maxB);
    return vector<Paket>(terurutNaik.begin() + l, terurutNaik.begin() + r);
}
#endif