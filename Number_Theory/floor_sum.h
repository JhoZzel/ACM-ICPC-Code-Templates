// Floor Sum

// https://github.com/9circled/circled9-Library
// sum{ floor (a*i + b) / m }   i = 0,1, .., n - 1
ll floor_sum(ll n, ll m, ll a, ll b){ // O(log(min(n,m)))
	ll a1 = a / m, a2 = a % m;
	ll b1 = b / m, b2 = b % m;
	if (a2 < 0) { a1--; a2 += m; }
	if (b2 < 0) { b1--; b2 += m; }
	ll S = n * (n - 1) / 2 * a1;
	if (a2 == 0) return S + b1 * n;
	ll k = (a2 * (n - 1) + b2) / m;
	return S + n * (k + b1) - floor_sum(k, a2, m, m + a2 - b2 - 1);
}

// https://atcoder.jp/contests/practice2/submissions/81469100
