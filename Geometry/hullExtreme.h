using ll = long long;
using pt = complex<ll>;

ll dot(pt a, pt b) { return real(conj(a) * b); }
ll cross(pt a, pt b) { return imag(conj(a) * b); }
int sgn(ll v) { return (v > 0) - (v < 0); }

// poly: convex hull ESTRICTO en CCW (sin puntos colineales), O(log n).
// Evalua el vector direccion dir(q) en cada vertice q y busca el vertice
// empujado lo mas a la IZQUIERDA posible de dir, de modo que todo el
// poligono quede completamente a la DERECHA de esa recta/rayo de soporte.
template<class Fun>
int extreme(const vector<pt>& poly, Fun dir) { 
	int n = sz(poly), low = 0, low_sgn;
	auto nx = [&](int i) { return i + 1 == n ? 0 : i + 1; };
	auto pr = [&](int i) { return i ? i - 1 : n - 1; };
	auto vertexCmp = [&](int i, int j) {
		return sgn(cross(dir(poly[j]), poly[j] - poly[i]));
	};
	auto isExtreme = [&](int i, int &i_sgn) {
		return (i_sgn = vertexCmp(nx(i), i)) >= 0 && vertexCmp(i, pr(i)) < 0;
	};
	for (int high = isExtreme(0, low_sgn) ? 1 : n; low + 1 < high;) {
		int mid = (low + high) / 2, mid_sgn;
		if (isExtreme(mid, mid_sgn)) return mid;
		if (low_sgn != mid_sgn ? low_sgn < mid_sgn
				: low_sgn == vertexCmp(low, mid)) high = mid;
		else low = mid, low_sgn = mid_sgn;
	}
	return low;
}



// 1. Tangentes desde un punto p ESTRICTAMENTE exterior al hull:
int t_izq = extreme(poly, [&](pt q) { return q - p; }); // rayo p->q mas CCW (izq)
int t_der = extreme(poly, [&](pt q) { return p - q; }); // rayo p->q mas CW  (der)
							
// 2. Optimización lineal sobre región convexa (dot product):
//    Como extreme va a la izquierda (+90 CCW), rotamos -90 CW la normal (a, b).
int id_max = extreme(poly, [&](pt) { return pt(b, -a); });  // max(a*x + b*y)
int id_min = extreme(poly, [&](pt) { return pt(-b, a); });  // min(a*x + b*y)

// 3. Posición / intersección respecto a una recta orientada A -> B:
int mas_izq = extreme(poly, [&](pt) { return B - A; }); // max cross(B - A, q - A)
int mas_der = extreme(poly, [&](pt) { return A - B; }); // min cross(B - A, q - A)
// Corta la recta AB si:
// cross(B - A, poly[mas_izq] - A) >= 0 && cross(B - A, poly[mas_der] - A) <= 0

// 4. Vértice soporte / antipodal para una arista e = P[i+1] - P[i]:
int opp = extreme(poly, [&](pt) { return e; }); // mas lejano a la izq de e
// En diferencia de Minkowski (A - B) en direccion n = (nx, ny):
// pt soporte = A[extreme(A, [&](pt){ return pt(n.y, -n.x); })]
//            - B[extreme(B, [&](pt){ return pt(-n.y, n.x); })];
