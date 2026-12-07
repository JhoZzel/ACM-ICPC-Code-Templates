// Fast subset transform
// Input: arrays of size 2^k; output: XOR/AND/OR convolution. Complexity: O(N log N).

/**
 * Author: Lucian Bicsi
 * Date: 2015-06-25
 * License: GNU Free Documentation License 1.2
 * Source: csacademy
 * Description: Transform to a basis with fast convolutions of the form
 * $\displaystyle c[z] = \sum\nolimits_{z = x \oplus y} a[x] \cdot b[y]$,
 * where $\oplus$ is one of AND, OR, XOR. The size of $a$ must be a power of two.
 * Time: O(N \log N)
 * Status: stress-tested
 */

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

using vl = vector<ll>;
using ii = pair<ll, ll>;

void FST(vl& a, bool inv) {
	for (int n = sz(a), step = 1; step < n; step *= 2) {
		for (int i = 0; i < n; i += 2 * step) for (int j = i; j < i + step; j++) {
			ll &u = a[j], &v = a[j + step]; tie(u, v) =
				//inv ? ii(v - u, u) : ii(v, u + v); // AND
				// inv ? ii(v, u - v) : ii(u + v, u); // OR /// include-line
				ii(u + v, u - v);                   // XOR /// include-line
		}
	}
	 if (inv) for (auto & x : a) x /= sz(a); // XOR only /// include-line
}

vl conv(vl a, vl b) {
	FST(a, 0); FST(b, 0);
	for (int i = 0; i < sz(a); i++) a[i] *= b[i];
	FST(a, 1); return a;
}

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n = 1 << 4;
	vector<int> a(n), b(n);
	for (int i = 0; i < n; i++) a[i] = random(0, n - 1);
	for (int i = 0; i < n; i++) b[i] = random(0, n - 1);
	vector<ll> A(n), B(n); // frecuencias
	for (int i = 0; i < n; i++) A[a[i]] += 1, B[b[i]] += 1;

	vector<int> c(n); // brute
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			c[a[i] ^ b[j]] += 1;
		}
	}
	for (int e : c) cout << e << " ";
	cout << endl;

	auto xd = conv(A, B);
	for (int e : xd) cout << e << " ";
	cout << endl;

	return 0;
}
