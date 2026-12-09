const int K = 60;
struct base {
    int size;
    array<ll, K> b;
    array<int, K> inds;
    array<ll, K> mask;
    pair<ll, ll> reduce(ll x) {
        ll m = 0;
        for (int i = K - 1; i >= 0; i--)
            if (bitcheck(x, i) and b[i]){
                x ^= b[i];
                m ^= mask[i];
            }
        return {x, m};
    }
    bool check(ll x) {
        return reduce(x).first == 0ll;
    }
    bool add(ll x, int ind) {
        auto p = reduce(x);
        x = p.first;
        if (x == 0) return false;
        size++;
        for(int i = K - 1; i >= 0; i--)
            if (bitcheck(x, i)) {
                b[i] = x;
                inds[i] = ind;
                mask[i] = p.second ^ (1ll << i);
                return true;
            }
        return true;
    }
    base() {
        size = 0;
        forn(i, K) b[i] = 0ll;
        forn(i, K) inds[i] = -1;
        forn(i, K) mask[i] = 0;
    }
};