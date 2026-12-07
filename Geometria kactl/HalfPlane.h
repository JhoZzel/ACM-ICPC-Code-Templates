// Half-plane intersection
// Input: directed lines, keeping their left side; output: intersection polygon. O(n log n).
/**
 * Author: Viktor Jost, Simon Lindholm
 * Date: 2021-03-22
 * License: CC0
 * Source: PR #90 kth-competitive-programming/kactl
 * Description: Computes the intersection of halfplanes. 
 * Each halfplane is given by a directed line (p, v), keeping the region to the LEFT of v.
 * Time: O(N \log N)
 * Status: Tested on Yosupo (Halfplane Intersection)
 */
#pragma once

#include "Point.h"

typedef Point<double> P;

struct Line {
    P p, v;
    double ang;
    Line() {}
    Line(P p, P v) : p(p), v(v), ang(atan2(v.y, v.x)) {}
    bool operator<(const Line& l) const { return ang < l.ang; }
    // True if q is to the right of or on the line
    bool side(P q) const { return v.cross(q - p) < 1e-9; } 
};

P lineInter(Line a, Line b) {
    return a.p + a.v * (b.v.cross(b.p - a.p) / a.v.cross(b.v));
}

vector<P> halfplaneIntersection(vector<Line> L) {
    // Caja delimitadora para evitar regiones infinitas
    P box[4] = {P(-1e9, -1e9), P(1e9, -1e9), P(1e9, 1e9), P(-1e9, 1e9)};
    rep(i,0,4) L.push_back({box[i], box[(i+1)%4] - box[i]});

    sort(all(L));
    deque<Line> q;
    deque<P> p;

    for (Line l : L) {
        if (q.empty()) { q.push_back(l); continue; }
        while (sz(p) && l.side(p.back())) q.pop_back(), p.pop_back();
        while (sz(p) && l.side(p.front())) q.pop_front(), p.pop_front();
        if (abs(q.back().v.cross(l.v)) < 1e-9) {
            if (q.back().v.dot(l.v) < 0) return {};
            if (l.side(q.back().p)) q.pop_back();
            else continue;
        }
        if (sz(q)) p.push_back(lineInter(q.back(), l));
        q.push_back(l);
    }

    while (sz(p) && q.front().side(p.back())) q.pop_back(), p.pop_back();
    while (sz(p) && q.back().side(p.front())) q.pop_front(), p.pop_front();

    if (sz(q) < 3) return {};
    vector<P> res(sz(q));
    rep(i,0,sz(q)) res[i] = lineInter(q[i], q[(i+1)%sz(q)]);
    return res;
}
