#include<bits/stdc++.h>
#define int long long
using namespace std;

vector<pair<int, int>> crear_grafo(priority_queue<pair<int, int>>& Q){
    vector<pair<int, int>> Edges;
    while(!Q.empty()){
        pair<int, int> p=Q.top();
        Q.pop();
        queue<pair<int, int>> aux;
        for(int i=0; i<p.first; i++){
            pair<int, int> q=Q.top();
            Q.pop();
            if(q.first!=1) aux.push({q.first-1, q.second});
            Edges.push_back({p.second, q.second});
        }
        while(!aux.empty()){Q.push(aux.front()); aux.pop();}
    }
    return Edges;
}

vector<pair<int, int>> solve1(int n, int m){
    int N = n;
    if(N%2==0) N--;
    vector<pair<int, int>> Edges;
    if(m==12){
        Edges.push_back({1, 4});
        Edges.push_back({1, 5});
        Edges.push_back({1, 6});
        Edges.push_back({2, 4});
        Edges.push_back({2, 5});
        Edges.push_back({2, 6});
        Edges.push_back({3, 4});
        Edges.push_back({3, 5});
        Edges.push_back({3, 6});
        Edges.push_back({4, 5});
        Edges.push_back({4, 6});
        Edges.push_back({5, 6});
        return Edges;
    }
    while(N>0){
        int g = (2*m+N-1)/N, r=N*g-2*m;
        //if(N<=12) cout<<N<<" "<<g<<" "<<r<<endl;
        if((r<g or g>=N/2+2) and g<N){
            priority_queue<pair<int, int>> Q;
            for(int i=1; i<=N; i++){
                if(i<=r) Q.push({g-1, i});
                else Q.push({g, i});
            }
            Edges=crear_grafo(Q);
            break;
        }
        N-=2;
    }
    return Edges;
}

vector<pair<int, int>> solve2(int n, int m){
    vector<pair<int, int>> Edges=solve1(n, m);
    if(Edges.empty() and n%2==0){
        if((n-1)*(n-2)/2<m){
            vector<pair<int, int>> aux = solve1(n, n*(n-1)/2-m);
            if(!aux.empty()){
            set<pair<int, int>> S;
            for(auto p: aux) S.insert({min(p.first, p.second), max(p.first, p.second)});
                for(int i=1; i<=n; i++){
                    for(int j=i+1; j<=n; j++){
                        if(S.find({i, j})==S.end()) Edges.push_back({i, j});
                    }
                }
            }
        }
    }
    return Edges;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    cin>>T;

    for(int dalekofrivia=T; dalekofrivia>0; dalekofrivia--){
        int n, m;
        cin>>n>>m;
        vector<pair<int, int>> Edges=solve2(n, m);
        if(Edges.empty()){
            cout<<"No\n";
        }else{
            cout<<"Yes\n";
            for(auto p: Edges) cout<<p.first<<" "<<p.second<<"\n";
        }
    }

    return 0;
}
