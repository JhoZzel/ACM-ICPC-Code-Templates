// Biconnected Components
// Finds vertex-biconnected components using DFS and low-link values

#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

const int N = 5e5 + 5; 

int n, m;
int dp[N], bck_hit[N];
int color[N];
stack<pair<int, int>> st;
vector<vector<int>> bcc;
vector<pair<int,int>> G[N];

void dfs_fft(int u, int p_id = -1) { 
	color[u] = 1;
	for (auto [v, id] : G[u]) {
		if (id == p_id) continue;

		if (color[v] == 1) { 
			dp[u] += 1;
			dp[v] -= 1;
			bck_hit[v] += 1; 
			st.emplace(u, v);
		} else if (color[v] == 0) {
			st.emplace(u, v);

			int hits_before = bck_hit[u];
			dfs_fft(v, id);
			int hits_from_v = bck_hit[u] - hits_before;
			dp[u] += dp[v];

			// Condition: no back-edge of the subtree jumps above u.
			// Esto significa que acabamos de aislar una componente biconexa.
			if (dp[v] == hits_from_v) {
				vector<int> comp;
				pair<int,int> edge;
				// Pop edges until reaching the edge (u, v) that started this branch.
				do {
					edge = st.top();
					st.pop();
					comp.emplace_back(edge.first);
					comp.emplace_back(edge.second);
				} while (edge != make_pair(u, v));

				sort(all(comp));
				comp.erase(unique(all(comp)), comp.end());
				bcc.emplace_back(comp);
			}
		}
	}
	color[u] = 2;
}

int main() {
	cin.tie(0)->sync_with_stdio(0);

	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		int u, v; 
		cin >> u >> v;  // 0-indexed
		G[u].emplace_back(v, i);
		G[v].emplace_back(u, i);
	}

	for (int i = 0; i < n; i++) {
		if (color[i]) continue;
		if (G[i].empty()) {
			bcc.push_back({i}); // An isolated node is a trivial biconnected component.
			color[i] = 2;
		} else {
			dfs_fft(i);
		}
	}

	cout << sz(bcc) << "\n";
	for (auto &comp : bcc) {
		cout << sz(comp) << " ";
		for (int u : comp) cout << u << " ";
		cout << "\n";
	}

	return 0;
}
