#include <bits/stdc++.h>
#pragma GCC target("avx2")
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
using namespace std;
using ll=long long;using ull=unsigned long long;
using uint=unsigned int;using ld=long double;
constexpr ll INF=1000000001000000001;
constexpr int IINF = 1001001001;
using pii=pair<int,int>;using pil=pair<int,ll>;using pli=pair<ll,int>;using pll=pair<ll,ll>;
using vi=vector<int>;using vvi=vector<vi>;using vvvi=vector<vvi>;
using vl=vector<ll>;using vvl=vector<vl>;using vvvl=vector<vvl>;using vvvvl=vector<vvvl>;
using vd=vector<double>;using vvd=vector<vd>;using vvvd=vector<vvd>;
template<class T>using vc=vector<T>;template<class T>using vvc=vector<vc<T>>;
#define rep(...) GET_MACRO(__VA_ARGS__,rep4,rep3,rep2)(__VA_ARGS__)
#define rrep(...) GET_MACRO(__VA_ARGS__,rrep4,rrep3,rrep2)(__VA_ARGS__)
#define GET_MACRO(_1, _2, _3, _4, NAME, ...) NAME
#define rep2(i,N) for(ll i=0;i<N;++i)
#define rep3(i,N,M) for(ll i=N;i<M;++i)
#define rep4(i,N,M,D) for(ll i=N;i<M;i+=D)
#define rrep2(i,N) for(ll i=N-1;i>=0;--i)
#define rrep3(i,M,N) for(ll i=N-1;i>=M;--i)
#define rrep4(i,M,N,D) for(ll i=N-1;i>=M;i-=D)
#define ALL(A) A.begin(),A.end()
#define UNIQUE(A) A.erase(unique(ALL(A)), A.end())
#define len(x) (int)x.size()
template<typename T> using min_priority_queue=priority_queue<T,vector<T>,greater<T>>;
template<class T> inline bool chmin(T& a,T b){if(a>b){a=b;return true;}return false;}
template<class T> inline bool chmax(T& a,T b){if(a<b){a=b;return true;}return false;}
#define Yes cout<<"Yes\n"
#define No cout<<"No\n"
#define YES cout<<"YES\n"
#define NO cout<<"NO\n"
inline void YesNo(bool ok){if(ok){Yes;}else{No;}}
inline void YESNO(bool ok){if(ok){YES;}else{NO;}}
constexpr int dx[]={1,0,-1,0,1,1,-1,-1};
constexpr int dy[]={0,1,0,-1,1,-1,1,-1};
template<class T> istream &operator>>(istream &is,vector<T> &v){for(auto &e:v)is>>e;return is;}
template<class T> ostream &operator<<(ostream &os,const vector<T> &v){for(auto &e:v)os<<e<<' ';return os;}
#define endl "\n"

int X[200][200000];
ll A[200000];
void main_(){
    int N;
    cin>>N;
    rep(i,N) cin>>A[i];
    const int B = 200; // 200 200 200 200
    rep(j,B)rep(i,N) X[j][i] = 0;
    rep(j,B)rep(i,N){
        ll t = i-(j+1)*A[i];
        if(t>=0) X[j][t]++;
    }
    ll ans = 0;
    rep(i,N){
        if(A[i]<=B) ans += X[A[i]-1][i];
        else{
            rep(j,A[i]+i,N,A[i])if(A[i]*A[j]+i==j) ans++;
        }
    }
    cout<<ans<<endl;
}
int main(){
    // ios::sync_with_stdio(false);cin.tie(nullptr);cout<<setprecision(12);
    int T = 1;
    cin>>T;
    while(T--) main_();
}