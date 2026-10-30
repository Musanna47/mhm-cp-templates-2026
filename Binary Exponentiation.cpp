#include "bits/stdc++.h"

using namespace std;

using ll = long long;

const int MOD = 1e9 + 7;

ll expo(ll b, ll e, ll m = MOD) {
    ll ans = 1;
    for (; e > 0; e >>= 1, b = b * b % m) {
        if (e & 1) ans = ans * b % m;
    }
    return ans;
}
