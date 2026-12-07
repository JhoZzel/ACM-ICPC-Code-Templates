// Monotonic Stack
//

void monotonic_stack() {
	int n; cin >> n;
	vector<int> a(n);
	for (int &e : a) cin >> e;
	vector<int> L(n), R(n);
	{ // Monotonick Stack  { a[i] <= a[j]  j \in [L[i], R[i]]  minimum in this range
		stack<int> s1,s2;
		for (int i = 0, j = n - 1; i < n; i++, j--) { // nearest smaller
			while(!s1.empty() and a[s1.top()] >= a[i]) s1.pop();
			while(!s2.empty() and a[s2.top()] >= a[j]) s2.pop();
			L[i] = s1.empty() ? 0 : s1.top() + 1;
			R[j] = s2.empty() ? n - 1 : s2.top() - 1;
			s1.push(i);
			s2.push(j);
		}
	}
}
