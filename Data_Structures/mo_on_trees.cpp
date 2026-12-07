// Mo on Trees
//

// Values on the vertex 
// 2 * N nodes in euler tour
// Complexity: Q.B + M ^2 / B   M = 2 * N -> [l, r]


#include <bits/stdc++.h>
using namespace std;

#define all(x) x.begin(), x.end()

using ll = long long;

const int B = 253; // ~ 2 * N / sqrt(Q)

struct Query {
	int l, r, z, idx;
	bool operator < (const Query other) const {
		int block_a = l / B, block_b = other.l / B;
		if (block_a != block_b) return block_a < block_b;
		return ((block_a & 1) ? (r > other.r) : (r < other.r)); 
	}
};

const int N = 4e4 + 4;
const int LOG = 16;

int n,q;
ll a[N];
int euler[2 * N];
int freq[N];
int timer, tin[N], tout[N];
int up[N][LOG];
vector<int> G[N];

void dfs(int u, int p = 0) {
	tin[u] = timer++;
	up[u][0] = p;
	for (int j = 1; j < LOG; j++) {
		up[u][j] = up[up[u][j - 1]][j - 1];
	}
	for (int v : G[u]) if (v != p) {
		dfs(v, u);
	}
	tout[u] = timer++; // duplicar
}

bool is_ancestor(int u, int v) {
	return tin[u] <= tin[v] and tout[u] >= tout[v];
}

int lca(int u, int v) {
	if (is_ancestor(u, v)) return u;
	if (is_ancestor(v, u)) return v;
	for (int j = LOG - 1; j >= 0; j--) {
		if (!is_ancestor(up[u][j], v)) {
			u = up[u][j];
		}
	}
	return up[u][0];
}

vector<int> mo_algorithm(vector<Query> Q) {
	vector<int> ans(Q.size());

	sort(all(Q));

	int cnt = 0;
	vector<int> p(n, 0);
	auto update = [&](int idx) { // update function
		int u = euler[idx];
		p[u] ^= 1;
		int add = p[u] ? 1 : -1;
		if (add == 1 and freq[a[u]] == 0) cnt++;
		if (add == -1 and freq[a[u]] == 1) cnt--;
		freq[a[u]] += add;
	};     

	int cur_l = 0, cur_r = -1; // euler
	for (Query q : Q) {
		while (cur_l > q.l) update(--cur_l);
		while (cur_r < q.r) update(++cur_r);
		while (cur_l < q.l) update(cur_l++);
		while (cur_r > q.r) update(cur_r--);
		if (q.z != -1) update(q.z);
		ans[q.idx] = cnt;
		if (q.z != -1) update(q.z);
	}

	return ans;
}

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	cin >> n >> q;
	vector<ll> t;
	for (int i = 0; i < n; i++) {
		cin >> a[i];
		t.push_back(a[i]);
	}

	sort(all(t));
	t.erase(unique(all(t)), t.end());
	for (int i = 0; i < n; i++) {
		a[i] = lower_bound(all(t), a[i]) - t.begin();
	}

	for (int i = 1; i < n; i++) {
		int u,v;
		cin >> u >> v;
		u--; v--;
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}

	dfs(0);

	for (int i = 0; i < n; i++) euler[tin[i]] = euler[tout[i]] = i;

	vector<Query> Q;
	for (int i = 0; i < q; i++) {
		int u,v;
		cin >> u >> v;
		u--; v--;
		if (tin[u] > tin[v]) swap(u, v);   
		int w = lca(u, v);

		if (u == w) {
			Q.push_back({tin[u], tin[v], -1, i});
		} else {
			Q.push_back({tout[u], tin[v], tin[w], i});
		}
	}


	vector<int> ans = mo_algorithm(Q);
	for (int e : ans) cout << e << "\n";

	return 0;
}

// https://www.spoj.com/problems/COT2/
// Problem: Number of differents colors in a path (u, v)
