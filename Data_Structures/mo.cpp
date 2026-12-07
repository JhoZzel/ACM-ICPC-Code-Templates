// Mo Algorithm
//

const int B = 317;

struct Query {
	int l, r, idx;
	bool operator < (const Query other) const {
		int block_a = l / B, block_b = other.l / B;
		if (block_a != block_b) return block_a < block_b;
		return ((block_a & 1) ? (r > other.r) : (r < other.r)); 
	}
};

vector<int> mo_algorithm(vector<Query> Q) {
	vector<int> ans(sz(Q));
	sort(all(Q));
	int cur_l = 0, cur_r = -1; // 0-indexed
	for (Query q : Q) {
		while (cur_l > q.l) update(--cur_l, 1);
		while (cur_r < q.r) update(++cur_r, 1);
		while (cur_l < q.l) update(cur_l++, -1);
		while (cur_r > q.r) update(cur_r--, -1);
		ans[q.idx] = get_answer();
	}
	return ans;
}
