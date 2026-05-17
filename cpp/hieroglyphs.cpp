#include "hieroglyphs.h"
#include <vector>

#include <bits/stdc++.h>
using namespace std;

using vi = vector<int>;
using vvi = vector<vi>;

// Remove values that are not present in both arrays.
// After this, 'a' and 'b' contain only values that appear in both.
void clean(vi& a, vi& b) {
    set<int> sa(a.begin(), a.end());
    set<int> sb(b.begin(), b.end());
    vi na, nb;
    for (int x : a) if (sb.count(x)) na.push_back(x);
    for (int x : b) if (sa.count(x)) nb.push_back(x);
    a.swap(na);
    b.swap(nb);
}

// Replace values in a and b with compressed ids 0..K-1.
// Return reverse map from id -> original value.
map<int,int> coordinate_compress(vi& a, vi& b) {
    int cc = 0;
    map<int,int> mp;        // original -> id
    map<int,int> rmp;       // id -> original
    for (int &x : a) {
        if (!mp.count(x)) {
            mp[x] = cc++;
            rmp[mp[x]] = x;
        }
        x = mp[x];
    }
    for (int &x : b) {
        if (!mp.count(x)) {
            mp[x] = cc++;
            rmp[mp[x]] = x;
        }
        x = mp[x];
    }
    return rmp;
}

// Check if 'b' is a subsequence of 'a'.
bool is_subsequence(const vi& a, const vi& b) {
    int j = 0;
    for (int x : a) {
        if (j < (int)b.size() && b[j] == x) ++j;
    }
    return j == (int)b.size();
}

// Build a candidate universal common subsequence using counts and queues.
// Returns empty vector on failure; otherwise returns candidate c.
vector<int> get_candidate(vector<int> a, vector<int> b) {
    int n = a.size(), m = b.size();
    if (n == 0 || m == 0) return {};

    int K = max(n, m) + 1; // safe upper bound for value ids
    vi occ_a(K, 0), occ_b(K, 0);
    for (int x : a) occ_a[x]++;
    for (int x : b) occ_b[x]++;

    queue<int> qa, qb;
    // indices in a that are "safe" to pick (occ_a <= occ_b)
    for (int i = 0; i < n; ++i) if (occ_a[a[i]] <= occ_b[a[i]]) qa.push(i);
    // indices in b that are "forced" picks (occ_a > occ_b)
    for (int i = 0; i < m; ++i) if (occ_a[b[i]] > occ_b[b[i]]) qb.push(i);

    vi c;
    // pointers and occurrence snapshots used to decide picks
    int ia_curr = 0, ib_curr = 0, ia_next = 0, ib_next = 0;
    vi occ_a_curr = occ_a, occ_a_next = occ_a;
    vi occ_b_curr = occ_b, occ_b_next = occ_b;

    while (!qa.empty() && !qb.empty()) {
        // move ia_next and ib_next to the front indices in queues
        while (ia_next < qa.front()) { occ_a_next[a[ia_next]]--; ++ia_next; }
        while (ib_next < qb.front()) { occ_b_next[b[ib_next]]--; ++ib_next; }

        int x = a[ia_next];
        int y = b[ib_next];

        int occ_x = occ_a_next[x];
        int occ_y = occ_b_next[y];

        // decide if picking x (from a) or y (from b) is valid
        bool a_good = (occ_a_next[y] >= occ_y && occ_b_curr[x] > occ_b_next[x]);
        bool b_good = (occ_b_next[x] >= occ_x && occ_a_curr[y] > occ_a_next[y]);

        // if both choices valid or both invalid, candidate construction fails
        if (a_good && b_good) return {};
        if (!a_good && !b_good) return {};

        if (a_good) {
            // pick x from a
            c.push_back(x);
            qa.pop();
            // advance ia_curr and decrement occ_a_curr for consumed indices
            while (ia_curr <= ia_next) { occ_a_curr[a[ia_curr]]--; ++ia_curr; }
            // advance ib_curr until we consume the matching x in b
            while (b[ib_curr] != x) { occ_b_curr[b[ib_curr]]--; ++ib_curr; }
            occ_b_curr[b[ib_curr]]--; ++ib_curr;
        } else {
            // pick y from b
            c.push_back(y);
            qb.pop();
            while (ib_curr <= ib_next) { occ_b_curr[b[ib_curr]]--; ++ib_curr; }
            while (a[ia_curr] != y) { occ_a_curr[a[ia_curr]]--; ++ia_curr; }
            occ_a_curr[a[ia_curr]]--; ++ia_curr;
        }
    }

    // append remaining queued picks
    while (!qa.empty()) { c.push_back(a[qa.front()]); qa.pop(); }
    while (!qb.empty()) { c.push_back(b[qb.front()]); qb.pop(); }

    // final sanity: c must be subsequence of both a and b
    return (is_subsequence(a, c) && is_subsequence(b, c)) ? c : vi();
}

// index_vector computes for each prefix of b the minimal index in a
// that introduces a new common subsequence ending with b[i].
vector<int> index_vector(const vi& a, const vi& b) {
    int n = a.size(), m = b.size();
    int maxv = 0;
    for (int x : a) maxv = max(maxv, x);
    for (int x : b) maxv = max(maxv, x);

    vvi a_occ(maxv + 1);
    for (int i = 0; i < n; ++i) a_occ[a[i]].push_back(i);
    for (int i = 0; i <= maxv; ++i) a_occ[i].push_back(n); // sentinel

    vi prev_occ_b(maxv + 1, -1);
    vector<pair<int,int>> min_stack; // monotone stack of (index in b, v[i])
    vi v(m);

    for (int i = 0; i < m; ++i) {
        int val = b[i];
        if (prev_occ_b[val] == -1) {
            v[i] = a_occ[val][0];
        } else {
            // find minimal v for previous occurrence and then next occurrence in a after that
            int min_val = lower_bound(min_stack.begin(), min_stack.end(),
                                      pair<int,int>(prev_occ_b[val], -1))->second;
            if (min_val < n) {
                v[i] = *lower_bound(a_occ[val].begin(), a_occ[val].end(), min_val + 1);
            } else v[i] = n;
        }
        while (!min_stack.empty() && min_stack.back().second >= v[i]) min_stack.pop_back();
        min_stack.emplace_back(i, v[i]);
        prev_occ_b[val] = i;
    }
    return v;
}

// RMQ (sparse table) for range minimum queries
template<class T>
struct RMQ {
    vector<vector<T>> jmp;
    RMQ(const vector<T>& V) : jmp(1, V) {
        for (int pw = 1, k = 1; pw * 2 <= (int)V.size(); pw *= 2, ++k) {
            jmp.emplace_back((int)V.size() - pw * 2 + 1);
            for (int j = 0; j < (int)jmp[k].size(); ++j)
                jmp[k][j] = min(jmp[k-1][j], jmp[k-1][j + pw]);
        }
    }
    T query(int a, int b) { // query min on [a,b)
        int dep = 31 - __builtin_clz(b - a);
        return min(jmp[dep][a], jmp[dep][b - (1 << dep)]);
    }
};

// Check the "no single crossing" structural condition described in the solution.
// Returns true if no forbidden crossing exists.
bool no_single_crossing(const vi& a, const vi& b, const vi& c) {
    int n = a.size(), m = b.size(), l = c.size();
    if (l == 0) return false;

    vi rb = b; reverse(rb.begin(), rb.end());
    vi rc = c; reverse(rc.begin(), rc.end());

    vi v_ab = index_vector(a, b);      // v for (a,b)
    vi v_rbc = index_vector(rb, rc);   // v for (reverse(b), reverse(c))
    RMQ<int> rmq(v_rbc);

    // v_max_rc_i[i] = how many of rc can be matched greedily starting at a[i]
    vi v_max_rc_i(n+1, 0);
    for (int i = n-1; i >= 0; --i) {
        v_max_rc_i[i] = v_max_rc_i[i+1];
        if (v_max_rc_i[i+1] < l && a[i] == rc[v_max_rc_i[i+1]]) v_max_rc_i[i]++;
        if (v_max_rc_i[i] > l) v_max_rc_i[i] = l;
    }

    // v_min_rc_i[j] = rightmost index in rc that remains after matching prefix b[0..j-1]
    vi v_min_rc_i(m+1);
    v_min_rc_i[0] = l - 1;
    for (int i = 0; i < m; ++i) {
        v_min_rc_i[i+1] = v_min_rc_i[i];
        if (v_min_rc_i[i] >= 0 && b[i] == rc[v_min_rc_i[i]]) v_min_rc_i[i+1]--;
        if (v_min_rc_i[i] < -1) v_min_rc_i[i] = -1;
    }

    for (int j = 0; j < m; ++j) {
        int ai = v_ab[j];
        if (ai == n) continue;
        int min_rc_i = v_min_rc_i[j+1];
        int max_rc_i = v_max_rc_i[ai+1];
        if (min_rc_i + 1 < max_rc_i) {
            if (rmq.query(min_rc_i + 1, max_rc_i) + j < m - 1) return false;
        }
    }
    return true;
}

// Verify candidate c by checking both directions of no_single_crossing.
bool verify(const vi& a, const vi& b, const vi& c) {
    if (c.empty()) return false;
    return no_single_crossing(a, b, c) && no_single_crossing(b, a, c);
}

// Main entry: compute UCS or return [-1] if none exists.
// Input arrays are copied because we modify them.
vector<int> ucs(vector<int> a, vector<int> b) {
    clean(a, b);
    if (a.empty() || b.empty()) return vector<int>(); // empty common subsequence

    map<int,int> rmp = coordinate_compress(a, b); // compress and get reverse map
    vi c = get_candidate(a, b);
    if (c.empty()) return vector<int>({-1}); // construction failed

    if (verify(a, b, c)) {
        // map compressed ids back to original values
        for (int &x : c) x = rmp[x];
        return c;
    }
    return vector<int>({-1});
}

