#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

struct Edge {
    int to;
    ll z;
};

struct ComponentResult {
    bool possible;
    int max_rods;
};

ll L[200005], R[200005];
vector<Edge> adj[200005];
int vis[200005]; // 0: unvisited, 1: visited
int signs[200005];
ll offsets[200005];
bool fixed_x;
ll fixed_val;
bool conflict;
vector<int> nodes;

void dfs(int u, int s, ll o) {
    vis[u] = 1;
    signs[u] = s;
    offsets[u] = o;
    nodes.push_back(u);

    for (auto &edge : adj[u]) {
        int v = edge.to;
        int next_s = -s;
        ll next_o = edge.z - o;

        if (!vis[v]) {
            dfs(v, next_s, next_o);
        } else {
            // Constraint check: (signs[u]*X + offsets[u]) + (signs[v]*X + offsets[v]) = edge.z
            ll combined_sign = (ll)signs[u] + signs[v];
            ll rhs = edge.z - offsets[u] - offsets[v];

            if (combined_sign == 0) {
                if (rhs != 0) conflict = true;
            } else {
                // fixed_val * combined_sign = rhs
                if (rhs % combined_sign != 0) {
                    conflict = true;
                } else {
                    ll val = rhs / combined_sign;
                    if (fixed_x && fixed_val != val) conflict = true;
                    fixed_x = true;
                    fixed_val = val;
                }
            }
        }
    }
}

void solve() {
    int N, M;
    if (!(cin >> N >> M)) return;

    for (int i = 1; i <= N; i++) {
        adj[i].clear();
        vis[i] = 0;
    }

    for (int i = 1; i <= N; i++) cin >> L[i];
    for (int i = 1; i <= N; i++) cin >> R[i];

    for (int i = 0; i < M; i++) {
        int u, v;
        ll z;
        cin >> u >> v >> z;
        adj[u].push_back({v, z});
        adj[v].push_back({u, z});
    }

    int total_max_rods = 0;
    for (int i = 1; i <= N; i++) {
        if (!vis[i]) {
            nodes.clear();
            fixed_x = false;
            conflict = false;
            dfs(i, 1, 0);

            if (conflict) {
                cout << -1 << endl;
                return;
            }

            if (fixed_x) {
                int count = 0;
                for (int u : nodes) {
                    ll val = (ll)signs[u] * fixed_val + offsets[u];
                    if (val >= L[u] && val <= R[u]) count++;
                }
                total_max_rods += count;
            } else {
                vector<pair<ll, int>> events;
                for (int u : nodes) {
                    ll low, high;
                    if (signs[u] == 1) {
                        low = L[u] - offsets[u];
                        high = R[u] - offsets[u];
                    } else {
                        low = offsets[u] - R[u];
                        high = offsets[u] - L[u];
                    }
                    if (low <= high) {
                        events.push_back({low, 1});
                        events.push_back({high + 1, -1});
                    }
                }
                sort(events.begin(), events.end());
                int current = 0, best = 0;
                for (int j = 0; j < events.size(); ) {
                    int k = j;
                    while (k < events.size() && events[k].first == events[j].first) {
                        current += events[k].second;
                        k++;
                    }
                    best = max(best, current);
                    j = k;
                }
                total_max_rods += best;
            }
        }
    }
    cout << total_max_rods << endl;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}