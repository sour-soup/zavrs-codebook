const int A = 26;
struct node {
    int nxt[A];
    int link, len;
    ll cnt;
    int& operator[](int x) {
        return nxt[x];
    }
    node() {
        memset(nxt, -1, sizeof(nxt));
        link = -1;
        cnt = 1;
    }
};
struct sf_aut {
    vector<node> st;
    int last;
    vector<int> used;
    sf_aut() {
        st.push_back(node());
        used.push_back(0);
        last = 0;
    }
    void expand(int c) {
        int cur = st.size();
        st.push_back(node());
        used.push_back(0);
        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p][c] == -1) {
            st[p][c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        }
        else {
            int q = st[p][c];
            if (st[q].len == st[p].len + 1) {
                st[cur].link = q;
            }
            else {
                int clone = st.size();
                st.push_back(node());
                used.push_back(0);
                st[clone] = st[q];
                st[clone].len = st[p].len + 1;
                st[clone].cnt = 1;
                while (p != -1 && st[p][c] == q) {
                    st[p][c] = clone;
                    p = st[p].link;
                }
                st[cur].link = st[q].link = clone;
            }
        }
        last = cur;
    }
    void calc(int v) {
        used[v] = 1;
        //cout << v << ' ' << st[v].cnt << endl;
        for (int i = 0; i < A; ++i) {
            if (st[v][i] == -1) continue;
            int u = st[v][i];
            if (!used[u]) calc(u);
            st[v].cnt += st[u].cnt;
        }
    }
    string get_k(ll k) {
        int cur = 0;
        string ans = "";
        ll sm = 0;
        while (sm != k) {
            bool fl = false;
            for (int i = 0; i < A; ++i) {
                if (st[cur][i] == -1) continue;
                int u = st[cur][i];
                if (sm + st[u].cnt < k) {
                    sm += st[u].cnt;
                }
                else {
                    sm++;
                    ans += char(i + 'a');
                    cur = u;
                    fl = true;
                    break;
                }
            }
            if (!fl && sm != k) return "No such line.";
        }
        return ans;
    }
};