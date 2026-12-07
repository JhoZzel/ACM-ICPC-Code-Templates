// LIS
//

int LIS(vector<int> &a) { 
	int n = a.size();
	vector<int> d(n + 1, INF);
	d[0] = -INF;
	int lis = 0;
	for (int x : a) {
		int j = lower_bound(all(d), x) - d.begin(); // strict <
		//int j = upper_bound(all(d), x) - d.begin(); // <=
		d[j] = x;
		lis = max(lis, j);
	}
	return lis;
}

vector<int> build_LIS(vector<int> &a) {  // reconstruction
	const int n = a.size();
	vector<pair<int,int>> d(n + 1, {INF, -1});
	vector<int> par(n, -1);
	d[0] = {-INF,-1};

	for (int i = 0; i < n; i++) {
		int j = lower_bound(all(d), pair{a[i], -INF}) - d.begin();
		if (a[i] < d[j].ff and d[j - 1].ff < a[i]) {
			d[j] = {a[i], i};
			par[i] = d[j - 1].ss;
		}
	}

	int len = n;
	while(d[len].ff == INF) len--;
	int u = d[len].ss;

	vector<int> lis;
	while (u != -1) {
		lis.push_back(u);
		u = par[u];
	}
	reverse(all(lis));

	return lis;
}
