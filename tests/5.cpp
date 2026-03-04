#include <iostream>
using namespace std;
int main(){
    int no;
    cin>>no;
    while(no--){
        long long a,b;
        cin>>a>>b;
        if(a>=b){
            cout<<"Alice"<<"\n";
            continue;
        }
        if(3*a>=2*b){
            cout<<"Bob"<<"\n";
            continue;
        }
        cout<<"Alice"<<"\n";
    }
}