// LCA O(1)
//

int tin[N], h[N];
int ST[2 * N][LOG];
vector<int> euler;

void pre_dfs(int u, int p) {
	tin[u] = euler.size();      
	euler.push_back(u);
	for (int v : G[u]) if (v != p) {
		h[v] = h[u] + 1;
		pre_dfs(v, u);
		euler.push_back(u);
	}
}

int f(int u, int v) {
	return (h[u] < h[v]) ? u : v;
}

void build() {
	int m = euler.size();
	for (int i = 0; i < m; i++) ST[i][0] = euler[i];
	for (int j = 1, d = 1; 2 * d <= m; j++, d <<= 1) {
		for (int i = 0; i + 2 * d <= m; i++) {
			ST[i][j] = f(ST[i][j - 1], ST[i + d][j - 1]);
		}
	}
}

int lca(int u, int v) { 
	int l = tin[u], r = tin[v];
	if (l > r) swap(l, r);
	int k = __lg(r - l + 1);
	int d = (1 << k);
	return f(ST[l][k], ST[r - d + 1][k]);
}
