#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace std::chrono;

const int INF = 1e9;

class Graph {
private:
    int V;
    vector<vector<int>> adj;

public:
    Graph(int vertices) : V(vertices), adj(vertices, vector<int>(vertices, 0)) {}
    void addEdge(int u, int v, int weight) {
        if (u < 0 || u >= V || v < 0 || v >= V || u == v) return;
        if (adj[u][v] == 0 || weight < adj[u][v]) {
            adj[u][v] = weight;
            adj[v][u] = weight;
        }
    }
    pair<vector<int>, vector<int>> dijkstra(int start, int end = -1) const {
        vector<int> dist(V, INF);
        vector<int> prev(V, -1);
        vector<bool> visited(V, false);

        dist[start] = 0;

        for (int i = 0; i < V; ++i) {
            int u = -1;
            for (int j = 0; j < V; ++j) {
                if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }

            if (u == -1 || dist[u] == INF) break;
            visited[u] = true;
            if (u == end) break;

            for (int v = 0; v < V; ++v) {
                if (adj[u][v] > 0 && !visited[v] && dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                    prev[v] = u;
                }
            }
        }

        return { dist, prev };
    }
    vector<int> getPath(int start, int end, const vector<int>& prev) const {
        vector<int> path;
        if (start < 0 || start >= V || end < 0 || end >= V) return path;
        if (start == end) return { start };
        if (prev[end] == -1) return path;

        for (int curr = end; curr != -1; curr = prev[curr]) {
            path.push_back(curr);
        }
        reverse(path.begin(), path.end());
        return path;
    }

    vector<vector<int>> floydWarshall() const {
        vector<vector<int>> dist(V, vector<int>(V, INF));

        for (int i = 0; i < V; ++i) {
            dist[i][i] = 0;
            for (int j = 0; j < V; ++j) {
                if (adj[i][j] > 0) dist[i][j] = adj[i][j];
            }
        }

        for (int k = 0; k < V; ++k) {
            for (int i = 0; i < V; ++i) {
                if (dist[i][k] == INF) continue;
                for (int j = 0; j < V; ++j) {
                    if (dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        return dist;
    }

    int findCenter(const vector<vector<int>>& dist) const {
        int center = -1;
        int minEcc = INF;

        for (int i = 0; i < V; ++i) {
            int ecc = 0;
            bool hasReachable = false;
            for (int j = 0; j < V; ++j) {
                if (i != j && dist[i][j] != INF) {
                    ecc = max(ecc, dist[i][j]);
                    hasReachable = true;
                }
            }
            if (hasReachable && ecc < minEcc) {
                minEcc = ecc;
                center = i;
            }
        }

        return center;
    }
};

Graph generateRandomGraph(int v) {
    Graph g(v);
    for (int i = 1; i < v; ++i) {
        int parent = rand() % i;
        g.addEdge(parent, i, rand() % 20 + 1);
    }
    int extraEdges = v * 2;
    for (int i = 0; i < extraEdges; ++i) {
        int u = rand() % v;
        int w = rand() % v;
        g.addEdge(u, w, rand() % 20 + 1);
    }
    return g;
}

int main() {
    setlocale(LC_ALL, "ru");
    srand(static_cast<unsigned>(time(nullptr)));
    const int N = 20;
    Graph g = generateRandomGraph(N);
    int start = rand() % N;
    int target = (start + 5) % N;

    auto [dDist, dPrev] = g.dijkstra(start, target);
    vector<int> path = g.getPath(start, target, dPrev);

    cout << "Старт: " << start << ", цель: " << target << "\n";
    cout << "Дейкстра расстояние до " << target << ": ";
    if (dDist[target] == INF) {
        cout << "недостижима\n";
    }
    else {
        cout << dDist[target] << ", путь: ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << path[i] << (i + 1 < path.size() ? " -> " : "\n");
        }
    }
    auto fwDist = g.floydWarshall();
    cout << "Центр графа (Флойд-Уоршелл): вершина " << g.findCenter(fwDist) << "\n";

    cout << "\nСравнение расстояний от вершины " << start << " (первые 5 вершин):\n";
    for (int j = 0; j < 5; ++j) {
        cout << "До " << j << ": Дейкстра = " << dDist[j]
            << ", Флойд = " << fwDist[start][j] << "\n";
    }
    cout << "\nЗамер времени (мкс):\n";
    cout << "V\tDijkstra (1 старт)\tFloyd-Warshall (все пары)\n";
    for (int v : {10, 20, 50, 100}) {
        Graph testG = generateRandomGraph(v);

        auto t1 = high_resolution_clock::now();
        testG.dijkstra(0);
        auto t2 = high_resolution_clock::now();

        auto t3 = high_resolution_clock::now();
        testG.floydWarshall();
        auto t4 = high_resolution_clock::now();
        cout << v << "\t"
            << duration_cast<microseconds>(t2 - t1).count() << "\t\t\t"
            << duration_cast<microseconds>(t4 - t3).count() << "\n";
    }
    return 0;
}