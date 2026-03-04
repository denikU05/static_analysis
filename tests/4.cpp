#include <bits/stdc++.h>
using namespace std;
using ll=long long;
int main()
{
    ll te;
    cin>>te;
    while (te--)
    {
        int n,x,j=2;
        cin>>n;
        vector<int> f(n,0),a;
        set<pair<int,int>> s;
        while (1)
        {
            cout<<"? "<<j<<endl;
            cin>>x;
            if (x==0) break;
            vector<int> b(x);
            for (int i=0;i<x;i++)
                cin>>b[i];
            for (auto &v:b) v--;
            for (int i=(int)b.size()-2;i>=0;i--)
                f[b[i]]++;
            for (int i=0;i<x-1;i++)
                s.insert({b[i],b[i+1]});
            j+=f[b[x-1]]+1;
            if (f[b[x-1]])
                for (int i=x-2;i>=0;i--) f[b[i]]+=f[b[x-1]];
            a=b;
        }
        cout<<"! "<<s.size()<<endl;
        for (auto &v:s)
            cout<<v.first+1<<" "<<v.second+1<<endl;

    }
}
