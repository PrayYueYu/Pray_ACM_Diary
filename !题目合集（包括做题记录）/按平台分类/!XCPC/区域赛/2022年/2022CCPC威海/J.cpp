#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+9,INF=1e9+7;
int T,i,j,n,k,a[N],b[N],ans;
map<int,int>M;
struct nod{int x,y;};
queue<nod>q;
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>T;
    while(T--){
        cin>>n>>k;ans=0;M.clear();
        M[-1]=0;b[0]=1;b[1]=-1;
        for(i=1;i<=n;i++)cin>>a[i];
        for(i=1;i<=k;i++){
            int x,y;
            cin>>x>>y;
            M[x]=y;
            if(y==0)b[++b[0]]=x;
        }
        b[++b[0]]=INF;
        for(auto [x,y]:M){
            if(!M.count(x+1)){
                q.push({x+1,INF});
            }
        }
        while(!q.empty()){
            nod t=q.front();q.pop();
            M[t.x]=t.y;
        }
        sort(a+1,a+1+n);i=1;j=1;
        sort(b+1,b+1+b[0]);
        for(auto [x,y]:M){
            if(x==b[i+1])i++;
            while(j<=n){
                if(y==0)break;
                if(a[j]>b[i+1])break;
                y--;
                ans+=(a[j]-x);j++;
            }
        }
        if(ans&1)cout<<"Pico"<<'\n';
        else cout<<"FuuFuu"<<'\n';
    }
    return 0;
}
/*
2
3 2
2 3 3
1 2
0 1
3 2
2 3 3
1 1
0 2
*/
