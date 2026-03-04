#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;
const ll inf = 1E18;
const int N = 2E5+5;
const int K = 365;

vector<ll>pos[N];

void solve(){
    int n;
    cin >> n;
    vector<ll>a(n+1);
    vector<ll> vis;
    vis.reserve(n);
    for(int i=1;i<=n;i++)
    {
        cin >> a[i];
        if(a[i]<=n)
        {
            if(pos[a[i]].empty()) vis.push_back(a[i]);
            pos[a[i]].push_back(i);
        }
    }
    ll ans = 0;
    for(ll x:vis)
    {
        auto &r1 = pos[x];
        for(ll y = 1; x*y <= n;y++)
        {
            auto &r2 = pos[y];
            if(r2.empty()) continue;
            ll d = x*y;
            if((int)r1.size()<=r2.size())
            {
                for(ll i:r1)
                {
                    ll j = i+d;
                    if(j<=n&& a[j]==y)ans++;
                }
            }
            else
            {
                for(ll j:r2)
                {
                    ll i = j-d;
                    if(i>=1&& a[i]==x)ans++;
                }
            }
        }
    }
    cout<<ans<<"\n";

    for(int v:vis)pos[v].clear();
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while(t--)
        solve();
    return 0;
}
