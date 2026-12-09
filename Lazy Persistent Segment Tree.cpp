#include "bits/stdc++.h"
using namespace std;
using ll = long long;

struct Node {
    Node* lc, * rc;
    ll sum, lazy;
    bool has_lazy;
    Node(ll val = 0) : lc(nullptr), rc(nullptr), sum(val), lazy(0), has_lazy(false) {}
    Node(Node* l, Node* r)
        : lc(l), rc(r), sum((l ? l->sum : 0) + (r ? r->sum : 0)), lazy(0), has_lazy(false) {
    }
    Node(Node* l, Node* r, ll s, ll lz, bool hlz) : lc(l), rc(r), sum(s), lazy(lz), has_lazy(hlz) {}
};

const int N = 1e5 + 5;
Node* roots[N];
int sz;
ll a[N];

Node* build(int l, int r) {
    if (l == r) { return new Node(a[l]); }
    int mid = l + (r - l) / 2;
    return new Node(build(l, mid), build(mid + 1, r));
}
Node* apply_lazy(Node* u, int l, int r, ll val) {
    ll new_sum = u->sum + val * (r - l + 1);
    return new Node(u->lc, u->rc, new_sum, u->lazy + val, true);
    // ll new_sum = val * (r - l + 1); // Replaces a[i] with val
    // return new Node(u->lc, u->rc, new_sum, val, true); // Replaces a[i] with val
}
Node* upd(Node* u, int l, int r, int ql, int qr, ll val) {
    if (l > qr || r < ql) { return u; }
    if (l >= ql && r <= qr) { return apply_lazy(u, l, r, val); }
    ll mid = l + (r - l) / 2;
    Node* left_child = u->lc;
    Node* right_child = u->rc;
    if (u->has_lazy) {
        left_child = apply_lazy(left_child, l, mid, u->lazy);
        right_child = apply_lazy(right_child, mid + 1, r, u->lazy);
    }
    Node* new_left = upd(left_child, l, mid, ql, qr, val);
    Node* new_right = upd(right_child, mid + 1, r, ql, qr, val);
    return new Node(new_left, new_right);
}
ll query(Node* u, int l, int r, int ql, int qr) {
    if (l > qr || r < ql) { return 0; }
    if (l >= ql && r <= qr) { return u->sum; }
    ll ret = 0;
    if (u->has_lazy) {
        ll overlap_l = max(l, ql);
        ll overlap_r = min(r, qr);
        ret = (overlap_r - overlap_l + 1) * u->lazy;
        // return ret; // Replaces a[i] with val 
    }
    int mid = l + (r - l) / 2;
    return ret + query(u->lc, l, mid, ql, qr) + query(u->rc, mid + 1, r, ql, qr);
}
Node* build() {
    return build(1, sz);
}
Node* upd(Node* u, int ql, int qr, ll val) {
    return upd(u, 1, sz, ql, qr, val);
}
ll query(Node* u, int ql, int qr) {
    return query(u, 1, sz, ql, qr);
}
