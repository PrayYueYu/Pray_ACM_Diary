#include<bits/stdc++.h>
#define int long long
#define db long double
using namespace std;
const db pi=acosl(-1.0);
int T,i,n,j,now,ff,st;
struct nod{
    int x,y,id;
    db cita;
}a[25009],b[25009];
bool cmp(nod x,nod y){
    if(x.cita==y.cita){
        return (x.x*x.x+x.y*x.y)<(y.x*y.x+y.y*y.y);
    }
    else return x.cita<y.cita;
}
int work(){
    int cnt=0,i,nn=now;
    for(i=1;i<=n;i++){
        if(i==now)continue;
        else{
            cnt++;
            b[cnt]={a[i].x-a[now].x,a[i].y-a[now].y,i,
            atan2l(a[i].y-a[now].y,a[i].x-a[now].x)};
            if(b[cnt].cita==-pi)b[cnt].cita+=2*pi;
        }
    }
    sort(b+1,b+1+cnt,cmp);
    map<db,int>M;
    vector<nod>ans;
    db cc=0;
    for(i=1;i<=cnt;i++){
        if(M.count(b[i].cita)){
            M[b[i].cita]+=1;
            now=b[i-1].id;cc=b[i-1].cita;
        }
        else{
            M[b[i].cita]+=1;
            ans.push_back(a[b[i].id]);
            if(ans.size()==4)break;
        }
    }
    if(ans.size()==4){
        cout<<"YES"<<'\n';
        cout<<a[now].x<<' '<<a[now].y<<'\n';
        for(auto [x,y,id,cita]:ans){
            cout<<x<<' '<<y<<'\n';
        }
        return 1;
    }
    else{
        if(M[cc]>=3&&nn==st){
            for(i=1;i<=cnt;i++){
                if(b[i].cita!=cc){
                    now=b[i].id;
                    break;
                }
            }
        }
        return 0;
    }
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>T;
    while(T--){
        cin>>n;now=1;ff=0;
        int nowy=1e8;
        for(i=1;i<=n;i++){
            cin>>a[i].x>>a[i].y;
            a[i].id=i;
            if(a[i].y<nowy){
                nowy=a[i].y;
                now=i;
            }
        }
        st=now;
        if(n<5){
            cout<<"NO"<<'\n';
            continue;
        }
        for(i=1;i<=4;i++){
            ff=work();
            if(ff)break;
        }
        if(ff==0)cout<<"NO"<<'\n';
    }
    return 0;
}
/*
1
5
0 0
2 2
4 4
-1000000 -1000000
999999 1000000
*/
