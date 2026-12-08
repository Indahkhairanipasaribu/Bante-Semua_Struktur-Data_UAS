#ifndef GRAPH_H
#define GRAPH_H
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <string>
using namespace std;

struct Edge { int u, v, w; };

class Graph {
private:
    int n;
    vector<vector<pair<int,int>>> adj;
    vector<Edge> edges;

    void dfsRek(int u, vector<bool> &vis, vector<int> &hasil) const {
        vis[u] = true;
        hasil.push_back(u);
        for (auto &e : adj[u])
            if (!vis[e.first]) dfsRek(e.first, vis, hasil);
    }

    static int cari(vector<int> &p, int x) { return p[x] == x ? x : p[x] = cari(p, p[x]); }

public:
    Graph(int jumlahSimpul) : n(jumlahSimpul), adj(jumlahSimpul) {}

    int jumlahSimpul() const { return n; }

    void tambahEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }

    void urutkanTetangga() {
        for (auto &lst : adj) sort(lst.begin(), lst.end());
    }

    const vector<vector<pair<int,int>>> &getAdj() const { return adj; }

    vector<int> bfs(int sumber, vector<int> &level) const {
        vector<int> hasil;
        vector<bool> vis(n, false);
        level.assign(n, -1);
        queue<int> q;
        q.push(sumber); vis[sumber] = true; level[sumber] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            hasil.push_back(u);
            for (auto &e : adj[u]) {
                if (!vis[e.first]) {
                    vis[e.first] = true;
                    level[e.first] = level[u] + 1;
                    q.push(e.first);
                }
            }
        }
        return hasil;
    }

    vector<int> dfs(int sumber) const {
        vector<int> hasil;
        vector<bool> vis(n, false);
        dfsRek(sumber, vis, hasil);
        return hasil;
    }

    void dijkstra(int sumber, vector<int> &dist, vector<int> &parent) const {
        dist.assign(n, INT_MAX);
        parent.assign(n, -1);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[sumber] = 0;
        pq.push({0, sumber});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto &e : adj[u]) {
                int v = e.first, w = e.second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    static vector<int> bangunJalur(const vector<int> &parent, int tujuan) {
        vector<int> jalur;
        for (int x = tujuan; x != -1; x = parent[x]) jalur.push_back(x);
        reverse(jalur.begin(), jalur.end());
        return jalur;
    }

    vector<Edge> kruskal(int &totalBobot) const {
        vector<Edge> sorted = edges;
        stable_sort(sorted.begin(), sorted.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
        vector<int> parent(n);
        for (int i = 0; i < n; i++) parent[i] = i;
        vector<Edge> mst;
        totalBobot = 0;
        for (const Edge &e : sorted) {
            int a = cari(parent, e.u), b = cari(parent, e.v);
            if (a != b) {
                parent[a] = b;
                mst.push_back(e);
                totalBobot += e.w;
                if ((int)mst.size() == n - 1) break;
            }
        }
        return mst;
    }
};
#endif