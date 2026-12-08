#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <string>
#include <vector>
#include <iostream>
using namespace std;

template <typename V>
class HashTable {
private:
    struct Node {
        string key;
        V value;
        Node *next;
        Node(const string &k, const V &v) : key(k), value(v), next(nullptr) {}
    };
    vector<Node *> table;
    int kapasitas;
    int jumlah;

    int hashFunc(const string &key) const {
        unsigned long h = 5381;
        for (char c : key) h = h * 33 + (unsigned char)c;
        return (int)(h % kapasitas);
    }

public:
    HashTable(int kap = 31) : table(kap, nullptr), kapasitas(kap), jumlah(0) {}
    HashTable(const HashTable &) = delete;
    HashTable &operator=(const HashTable &) = delete;

    ~HashTable() {
        for (int i = 0; i < kapasitas; i++) {
            Node *cur = table[i];
            while (cur) { Node *tmp = cur; cur = cur->next; delete tmp; }
        }
    }

    void insert(const string &key, const V &value) {
        int idx = hashFunc(key);
        for (Node *cur = table[idx]; cur; cur = cur->next) {
            if (cur->key == key) { cur->value = value; return; }
        }
        Node *baru = new Node(key, value);
        baru->next = table[idx];
        table[idx] = baru;
        jumlah++;
    }

    V *find(const string &key) {
        int idx = hashFunc(key);
        for (Node *cur = table[idx]; cur; cur = cur->next)
            if (cur->key == key) return &cur->value;
        return nullptr;
    }

    bool remove(const string &key) {
        int idx = hashFunc(key);
        Node *cur = table[idx], *prev = nullptr;
        while (cur) {
            if (cur->key == key) {
                if (prev) prev->next = cur->next; else table[idx] = cur->next;
                delete cur; jumlah--; return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }

    int size() const { return jumlah; }
    int bucketIndex(const string &key) const { return hashFunc(key); }

    int panjangChain(int idx) const {
        int n = 0;
        for (Node *cur = table[idx]; cur; cur = cur->next) n++;
        return n;
    }
    int getKapasitas() const { return kapasitas; }
};
#endif