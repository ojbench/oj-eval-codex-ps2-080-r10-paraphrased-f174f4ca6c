#include <bits/stdc++.h>
using namespace std;

class Solver {
public:
    void run() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        cin >> n >> m;
        graph.assign(n + 1, {});
        edges.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;
            edges.push_back({u, v});
            graph[u].push_back({v, i});
            graph[v].push_back({u, i});
        }

        dfn.assign(n + 1, 0);
        low.assign(n + 1, 0);
        bad.assign(n + 1, false);
        color.assign(n + 1, -1);
        in_component.assign(n + 1, false);

        for (int i = 1; i <= n; ++i) {
            if (dfn[i] == 0) {
                tarjan(i, -1);
            }
        }

        int answer = 0;
        for (int i = 1; i <= n; ++i) {
            if (!bad[i]) {
                ++answer;
            }
        }
        cout << answer << '\n';
    }

private:
    int n = 0;
    int m = 0;
    int timer = 0;
    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> graph;
    vector<int> dfn;
    vector<int> low;
    vector<bool> bad;
    vector<int> color;
    vector<bool> in_component;
    vector<int> edge_stack;
    vector<int> vertex_buffer;

    void tarjan(int u, int parent_edge) {
        dfn[u] = low[u] = ++timer;
        for (auto [v, edge_id] : graph[u]) {
            if (edge_id == parent_edge) {
                continue;
            }
            if (dfn[v] == 0) {
                edge_stack.push_back(edge_id);
                tarjan(v, edge_id);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    extract_component(edge_id);
                }
            } else if (dfn[v] < dfn[u]) {
                edge_stack.push_back(edge_id);
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    void extract_component(int stop_edge) {
        vector<int> component_edges;
        vertex_buffer.clear();
        while (true) {
            int edge_id = edge_stack.back();
            edge_stack.pop_back();
            component_edges.push_back(edge_id);

            auto [u, v] = edges[edge_id];
            if (!in_component[u]) {
                in_component[u] = true;
                vertex_buffer.push_back(u);
            }
            if (!in_component[v]) {
                in_component[v] = true;
                vertex_buffer.push_back(v);
            }
            if (edge_id == stop_edge) {
                break;
            }
        }

        bool bipartite = true;
        queue<int> q;
        for (int vertex : vertex_buffer) {
            color[vertex] = -1;
        }
        for (int start : vertex_buffer) {
            if (color[start] != -1) {
                continue;
            }
            color[start] = 0;
            q.push(start);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto [v, edge_id] : graph[u]) {
                    if (!in_component[v]) {
                        continue;
                    }
                    if (color[v] == -1) {
                        color[v] = color[u] ^ 1;
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        bipartite = false;
                    }
                }
            }
        }

        if (!bipartite) {
            for (int vertex : vertex_buffer) {
                bad[vertex] = true;
            }
        }
        for (int vertex : vertex_buffer) {
            in_component[vertex] = false;
            color[vertex] = -1;
        }
    }
};

int main() {
    Solver solver;
    solver.run();
    return 0;
}
