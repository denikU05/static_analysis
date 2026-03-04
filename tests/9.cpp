#pragma GCC optimize("O3")
#pragma GCC optimization("Ofast,unroll-loops")
#pragma GCC target("popcnt")
#include <bitset>
#include <iostream>
using namespace std;

using ll=long long;
#define all(c) begin(c),end(c)
#define pb push_back
#define sz(c) ll((c).size())

const ll N = 5e5+5;

void solve() {
	ll n,m; scanf("%lld%lld", &n, &m);
	char s[N],t[N]; scanf("%s%s", s,t );

	bitset<N> v[26] = {};
	for(ll i=0;i<n;i++) v[s[i]-'a'].set(i);

	ll res=0;

	bitset<N> c1,c2;
	for(ll i=0;i<m;i++) {

		c2 = (c1<<1) | ((c2<<1) & v[t[i]-'a']);
		c2[n]=0;
		c1 = (c1<<1) & v[t[i]-'a'];
		c2[n]=0;

		if(!c1.any() && !c2.any()) {
			res++;
			c1 = v[t[i]-'a'];
			c2.set();
		}
	}

	cout << res << '\n';
}

int main() { cin.sync_with_stdio(0); cin.tie(0);


	ll t=1; scanf("%lld",&t);
	while(t--) solve();
}

