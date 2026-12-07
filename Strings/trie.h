// Trie
//

const int LOG = 61;
const int N = 1e5 + 5;  

struct Trie{ 
	int nodes = 0;
	vector<vector<int>> trie;

	Trie(int n) : trie((n + 5) * LOG, vector<int>(2, 0)) {}

	void add(ll x) { // Insert X in the trie
		int r = 0;
		for (int i = LOG - 1; i >= 0; i--) {
			int ch = (x >> i) & 1;
			if (!trie[r][ch]) trie[r][ch] = ++nodes;
			r = trie[r][ch];
		}
	}

	ll query(ll x) { // max(X XOR Y) when Y is in the trie
		ll ans = 0;
		int r = 0;
		for (int i = LOG - 1; i >= 0; i--) {
			int ch = (x >> i) & 1;
			if (trie[r][ch ^ 1]) {
				ans += (1ll << i);
				r = trie[r][ch ^ 1];
			} 
			else r = trie[r][ch];
		}
		return ans;
	}
};
