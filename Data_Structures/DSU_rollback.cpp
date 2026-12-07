// DSU - rollback
//

struct DSU {
	int n;
	vector<int> par, sub;
	vector<pair<int,int>> H; // history
	DSU(int n): n(n) {
		par.resize(n);
		sub.assign(n, 1);
		iota(all(par), 0);
	}
	int get(int a) { // must not do compression
		return (a == par[a]) ? a : get(par[a]);
	}
	bool join(int a, int b) {
		a = get(a); 
		b = get(b);
		if (a == b) return 0;
		if (sub[a] < sub[b]) swap(a, b);
		par[b] = a;
		sub[a] += sub[b];
		H.emplace_back(a, b);
		return 1;
	}
	void rollback() {
		auto [a, b] = H.back();
		H.pop_back();
		par[b] = b;
		sub[a] -= sub[b];
	}
};


