#include <bits/stdc++.h>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
#define nl << '\n';

typedef tree<
    ll,
    null_type,
    less_equal<ll>,
    rb_tree_tag,
    tree_order_statistics_node_update
> o_multiset;

const ll N = 1e5 + 5, M = 1e9 + 7;

void solve(ll tc) {
    ll n;
    cin >> n;
    vector<ll> a(n + 1);
    for (ll i = 1; i <= n; i++) {
        cin >> a[i];
    }
    ll c = 0;
    for (ll mult = 1; mult * mult <= n; mult++) {
        for (ll i = 1; i <= n; i++) {
            ll j = i + mult * a[i];
            if (j <= n && a[j] == mult) {
                c++;
            }
        }
        for (ll j = 1; j <= n; j++) {
            if (a[j] * a[j] <= n) {
                continue;
            }
            ll i = j - mult * a[j];
            if (i >= 1 && i < j && a[i] == mult) {
                c++;
            }
        }
    }
    cout << c nl
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    ll t = 1;
    cin >> t;
    for (ll i = 1; i <= t; i++) {
        solve(i);
    }
    return 0;
}