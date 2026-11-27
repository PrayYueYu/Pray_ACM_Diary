#include<bits/stdc++.h>
#define int long long
using namespace std;
string s;
int n,m,i,j,mini,ans,a[6],b[6],ff;
map<string,int>M;
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n;
    for(i=1;i<=n;i++){
        for(j=1;j<=5;j++){
            cin>>s;M[s]=1;
        }
    }
    cin>>m;
    for(i=1;i<=m;i++){
        cin>>s>>j;
        if(M[s]==1)b[j]++;
        else a[j]++;
    }
    for(ans=1;ans<=201;ans++){
        ff=0;
        for(i=1;i<=5;i++){
            if(b[i]>0){
                ff=i;
                b[i]--;
                break;
            }
        }
        if(ff==0){
            ans--;
            cout<<ans<<'\n';
            return 0;
        }
        for(i=1;i<=5;i++){
            if(i==ff)continue;
            if(a[i]>0)a[i]--;
            else if(b[i]>0)b[i]--;
            else{
                ans--;
                cout<<ans<<'\n';
                return 0;
            }
        }
    }
    return 0;
}
