// Union of Rectangles -- covered-length segment tree
// Segment tree for the sweep-line solution of axis-aligned rectangle union; update covered Y-intervals and query their total length.

#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> cnt;
    vector<long long> len;
    vector<long long> Y; // Arreglo de coordenadas Y unicas y ordenadas

    SegTree(const vector<long long>& y_vals) {
        Y = y_vals;
        n = Y.size() - 1; // Cantidad de intervalos elementales
        cnt.assign(4 * n + 1, 0);
        len.assign(4 * n + 1, 0);
    }

    // v: nodo actual | [tl, tr]: rango del nodo | [l, r]: rango del query
    void update(int v, int tl, int tr, int l, int r, int val) {
        // Fuera de rango
        if (l > tr || r < tl) return;
        
        // Cubre totalmente el rango del nodo actual
        if (l <= tl && tr <= r) {
            cnt[v] += val;
        } else {
            // Cubre parcialmente, propagar a los hijos
            int tm = tl + (tr - tl) / 2;
            update(2 * v, tl, tm, l, r, val);
            update(2 * v + 1, tm + 1, tr, l, r, val);
        }

        // --- LA MAGIA: Recalcular la longitud cubierta para este nodo ---
        if (cnt[v] > 0) {
            // Si esta cubierto por completo, la longitud es la fisica total
            len[v] = Y[tr + 1] - Y[tl];
        } else {
            // Si no esta cubierto por completo, depende de los hijos
            if (tl == tr) {
                len[v] = 0; // Es hoja
            } else {
                len[v] = len[2 * v] + len[2 * v + 1]; // Suma de hijos
            }
        }
    }

    // Wrapper para no pasar la raiz y limites todo el tiempo
    void update(int l, int r, int val) {
        if (l <= r) update(1, 0, n - 1, l, r, val);
    }

    // La longitud total cubierta en todo el eje Y siempre esta en la raiz
    long long get_covered_length() {
        return len[1];
    }

    // l y r son los indices de los intervalos (comprimidos), igual que en el update
    long long query(int v, int tl, int tr, int l, int r) {
        // 1. Totalmente fuera de rango
        if (l > tr || r < tl) return 0;
        
        // 2. LA MAGIA DEL QUERY: 
        // Si este nodo esta cubierto por completo (cnt > 0), no necesitamos bajar.
        // Toda la interseccion de este nodo con el rango del query esta cubierta.
        if (cnt[v] > 0) {
            int overlap_l = max(tl, l);
            int overlap_r = min(tr, r);
            return Y[overlap_r + 1] - Y[overlap_l];
        }
        
        // 3. El query cubre totalmente a este nodo (y cnt == 0)
        // Retornamos lo que el nodo ya precalculo gracias a sus hijos.
        if (l <= tl && tr <= r) {
            return len[v];
        }
        
        // 4. Cobertura parcial y nodo no cubierto totalmente. Buscar en los hijos.
        int tm = tl + (tr - tl) / 2;
        return query(2 * v, tl, tm, l, r) + query(2 * v + 1, tm + 1, tr, l, r);
    }

    // Wrapper para que sea facil de llamar desde el main
    long long query(int l, int r) {
        if (l > r) return 0;
        return query(1, 0, n - 1, l, r);
    }
};
