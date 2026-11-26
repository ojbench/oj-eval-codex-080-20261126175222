#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::vector<std::pair<int, int>>> graph(n);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        if (u == v) continue;  // A single guest is not a valid banquet.
        int id = static_cast<int>(edges.size());
        edges.emplace_back(u, v);
        graph[u].emplace_back(v, id);
        graph[v].emplace_back(u, id);
    }

    std::vector<int> discovery(n), low(n), parent(n, -1), parent_edge(n, -1);
    std::vector<int> parity(n), next_edge(n);
    std::vector<char> eligible(n, false);
    std::vector<int> dfs, edge_stack, component;
    dfs.reserve(n);
    edge_stack.reserve(edges.size());
    component.reserve(edges.size());
    int timer = 0;

    for (int root = 0; root < n; ++root) {
        if (discovery[root]) continue;
        discovery[root] = low[root] = ++timer;
        dfs.push_back(root);
        while (!dfs.empty()) {
            int u = dfs.back();
            if (next_edge[u] < static_cast<int>(graph[u].size())) {
                auto [v, id] = graph[u][next_edge[u]++];
                if (id == parent_edge[u]) continue;
                if (!discovery[v]) {
                    parent[v] = u;
                    parent_edge[v] = id;
                    parity[v] = parity[u] ^ 1;
                    discovery[v] = low[v] = ++timer;
                    edge_stack.push_back(id);
                    dfs.push_back(v);
                } else if (discovery[v] < discovery[u]) {
                    low[u] = std::min(low[u], discovery[v]);
                    edge_stack.push_back(id);
                }
                continue;
            }

            dfs.pop_back();
            int p = parent[u];
            if (p == -1) continue;
            low[p] = std::min(low[p], low[u]);
            if (low[u] < discovery[p]) continue;

            // This suffix is one vertex-biconnected component. DFS depth
            // parity is a bipartite coloring exactly when no edge conflicts.
            component.clear();
            bool odd = false;
            int id;
            do {
                id = edge_stack.back();
                edge_stack.pop_back();
                component.push_back(id);
                auto [a, b] = edges[id];
                odd = odd || parity[a] == parity[b];
            } while (id != parent_edge[u]);

            if (odd) {
                for (int edge : component) {
                    auto [a, b] = edges[edge];
                    eligible[a] = eligible[b] = true;
                }
            }
        }
    }

    std::cout << std::count(eligible.begin(), eligible.end(), false) << '\n';
}
