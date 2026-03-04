#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <random>
#include <cassert>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <map>
#include <numeric>
#include <set>
#include <deque>
#include <queue>
#include <unordered_map>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using str = string;

template<typename T>
istream& operator>>(istream& in, vector<T>& a) {
        for (T& x : a) in >> x;
        return in;
}

template<typename T>
ostream& operator<<(ostream& out, vector<T>& a) {
        for (T& x : a) out << x << " ";
        cout << '\n';
        return out;
}

mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
mt19937_64 rnd_64(chrono::steady_clock::now().time_since_epoch().count());

#define YES cout << "YES" << '\n'
#define NO cout << "NO" << '\n'
#define Yes cout << "Yes" << '\n'
#define No cout << "No" << '\n'
#define ask(t) { cout << (t ? "YES" : "NO") << '\n'; }
#define lb lower_bound
#define ub upper_bound
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define FOR(i, a, b) for(ll i = a; i < b; i++)
#define ROF(i, a, b) for(ll i = a; i >= b; i--)
#define each(a) for(auto& c : a)
#define pb push_back
#define eb emplace_back
#define szatie(v) sort(all(v)); v.erase(unique(all(v)), v.end())
#define multitest ll t; cin >> t; while(t--)
#define SUM(v) accumulate(all(v), 0ll)
#define MIN(v) *min_element(all(v))
#define MAX(v) *max_element(all(v))
#define vl vector<ll>
#define vvl vector<vl>
#define vvvl vector<vvl>

void solve() {
        ll n; cin >> n;
        vl p(n), a(n);
        cin >> p >> a;
	bool done = true;
        vector<bool> was(n + 1);
        vector<ll> pos(n + 1);
        FOR(i, 0, n)pos[p[i]] = i;
        ll mx = -1;
	FOR(i, 0, n) {
                if (!was[a[i]]) {
                        done = done && mx < pos[a[i]];
                        mx = pos[a[i]];
                        was[a[i]] = true;
                }
                else if (i == 0 || a[i - 1] == a[i]) {
                        was[a[i]] = true;
                }
                else {
                        done = false;
                }
	}
        if (done)YES;
        else NO;
}

signed main() {
        ios_base::sync_with_stdio(0);
        cin.tie(0);
#ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
#endif
        multitest solve();
}