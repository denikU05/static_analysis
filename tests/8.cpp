#include <bits/stdc++.h>
#define ll long long
#define mp make_pair
#define fi first
#define se second
#define pb push_back
#define vi vector<int>
#define pi pair<int, int>
#define mod 998244353
template<typename T> bool chkmin(T &a, T b){return (b < a) ? a = b, 1 : 0;}
template<typename T> bool chkmax(T &a, T b){return (b > a) ? a = b, 1 : 0;}
ll ksm(ll a, ll b) {if (b == 0) return 1; ll ns = ksm(a, b >> 1); ns = ns * ns % mod; if (b & 1) ns = ns * a % mod; return ns;}
using namespace std;

typedef unsigned long long u64;
int n, m;

bool checksum(vi d, int m) {
	map<int, int> cnt;
	for (auto x : d) cnt[x] += 1;
	vector<pi> num;
	for (auto x : cnt) num.pb(mp(x.se, x.fi));
	sort(num.begin(), num.end());
	function<bool(int, int)> dfs = [&](int x, int s) {
		if (x == num.size() - 1) {
			return s % num.back().se == 0 && s / num.back().se <= num.back().fi;
		} else {
			for (int i = 0; i <= num[x].fi && i * num[x].se <= s; i++) {
				if (dfs(x + 1, s - i * num[x].se)) return true;
			}
		}
		return false;
	};
	return dfs(0, m);
}

bool is_graphical(vi d) {
	int n = d.size();
	sort(d.rbegin(), d.rend());
	int s = 0;
	for (auto x : d) s += x;
	if (s % 2 != 0) return false;

    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + d[i];

    for (int j = 1; j <= n; ++j) {
        long long lhs = pref[j];
        long long rhs = (long long)j * (j - 1);
        for (int i = j + 1; i <= n; ++i) rhs += min(j, d[i - 1]);
        if (lhs > rhs) return false;
    }
    return true;
}
vi getminn(int m) {
	if (m == 1 || m == 2 || m == 4 || m == 6) {
		return {};
	}
	int d = 1;
	while (d * (d - 1) < 2 * m) d += 1;
	while (true) {
		for (int d1 = d - 1; d1 * d >= 2 * m; d1--)  {
			for (int c1 = 1; c1 <= d - 1 && c1 * d1 <= 2 * m; c1++) {
				int c2 = d - c1;
				if (2 * m - d1 * c1 > 0 && (2 * m - d1 * c1) % c2 == 0) {
					int d2 = (2 * m - d1 * c1) / c2;
					if (d2 <= d1) {
						vi deg;
						for (int i = 0; i < c1; i++) deg.pb(d1);
						for (int i = 0; i < c2; i++) deg.pb(d2);
						if (is_graphical(deg)) {
							if (!checksum(deg, m)) return deg;
						}
					}
				}
				for (int c2 = 1; c2 <= 10; c2 += 1) {
					int c3 = d - c1 - c2;
					if (c3 <= 0) continue;
					for (int d3 = d1; d3 >= 0; d3--) {
						int d2 = 2 * m - (d3 * c3 + d1 * c1);
						if (d2 <= 0 || d2 % c2 != 0) continue;
						d2 /= c2;
						if (d2 >= 1 && d2 < d) {
							vi deg;
							for (int i = 0; i < c1; i++) deg.pb(d1);
							for (int i = 0; i < c2; i++) deg.pb(d2);
							for (int i = 0; i < c3; i++) deg.pb(d3);
							if (is_graphical(deg)) {
								if (!checksum(deg, m)) {
									return deg;
								}
							}
						}
					}
				}
			}
		}
		d += 1;
	}
}

void construct(vector<int> d) {
    vector<pi> edges;
    vector<pi> cur;
    int n = d.size();
    for (int i = 0; i < n; ++i) {
        if (d[i]) cur.pb({d[i], i + 1});
    }

    while (!cur.empty()) {
        sort(cur.rbegin(), cur.rend());
        int u_deg = cur[0].first;
        int u_id = cur[0].second;
        cur.erase(cur.begin());

		if (u_deg > (int)cur.size()) assert(false);

        for (int i = 0; i < u_deg; ++i) {
            edges.pb({min(u_id, cur[i].second), max(u_id, cur[i].second)});
            cur[i].first--;
        }

        vector<pi> next_v;
        for (auto p : cur) if (p.first > 0) next_v.pb(p);
        cur = next_v;
    }

    for (auto [u, v] : edges) cout << u << " " << v << "\n";
}
void solve() {
	cin >> n >> m;
	if (m == 1 || m == 2 || m == 4 || m == 6) {
		cout << "No\n";
		return;
	}
	auto x = getminn(m);
	if (x.size() > n) {
		cout << "No\n";
		return;
	}
	cout << "Yes\n";
	construct(x);
}

int main() {
	/*for (int i = 1; i <= 2000; i++) {
		cout << i << " " << getminn(i).size() << "\n";
	}
	return 0;*/
	ios::sync_with_stdio(false);
	cin.tie(0);
	int t;
	cin >> t;
	while (t--) {
		solve();
	}
	return 0;
}