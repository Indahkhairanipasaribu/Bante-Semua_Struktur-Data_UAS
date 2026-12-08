#ifndef SORTING_H
#define SORTING_H
#include <vector>
using namespace std;

// Merge Sort generik (stabil, O(n log n)).
// cmp(a,b) bernilai true jika a harus berada SEBELUM b.
template <typename T, typename Cmp>
void merge(vector<T> &a, int kiri, int tengah, int kanan, Cmp cmp) {
    vector<T> L(a.begin() + kiri, a.begin() + tengah + 1);
    vector<T> R(a.begin() + tengah + 1, a.begin() + kanan + 1);
    size_t i = 0, j = 0;
    int k = kiri;
    while (i < L.size() && j < R.size()) {
        if (cmp(R[j], L[i])) a[k++] = R[j++];   // ambil kanan hanya jika benar2 lebih kecil (stabil)
        else a[k++] = L[i++];
    }
    while (i < L.size()) a[k++] = L[i++];
    while (j < R.size()) a[k++] = R[j++];
}

template <typename T, typename Cmp>
void mergeSort(vector<T> &a, int kiri, int kanan, Cmp cmp) {
    if (kiri >= kanan) return;
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSort(a, kiri, tengah, cmp);
    mergeSort(a, tengah + 1, kanan, cmp);
    merge(a, kiri, tengah, kanan, cmp);
}

template <typename T, typename Cmp>
void mergeSort(vector<T> &a, Cmp cmp) {
    if (!a.empty()) mergeSort(a, 0, (int)a.size() - 1, cmp);
}
#endif
