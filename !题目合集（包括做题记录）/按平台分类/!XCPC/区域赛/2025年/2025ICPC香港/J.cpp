#include<bits/stdc++.h>
#define int long long
using namespace std;
int T,i,n,x,y,tt;
struct nod{
    int sum,s=0;
    vector<int>t;
};
priority_queue<int,vector<int>,greater<int>>q[4];
bool cmp(nod x,nod y){return x.sum<y.sum;}
bool solve(){
    nod a[4];
    cin>>n>>a[1].sum>>a[2].sum>>a[3].sum;
    for(i=1;i<=n;i++){
        cin>>x>>y;
        a[x].t.push_back(y);
    }
    cin>>tt;
    for(i=1;i<=3;i++)for(int j:a[i].t)a[i].s+=j;
    sort(a+1,a+4,cmp);
    for(i=1;i<=3;i++){
        a[i].s+=a[i-1].s;
        if(a[i].s>a[i].sum)return 0;
    }
    for(i=1;i<=3;i++)for(int j:a[i].t)q[i].push(j);
    vector<int>ans;int ANS=0;
    while(!q[2].empty()||!q[3].empty()){
        if(q[2].empty()){
            int r=q[3].top();
            if(r+a[1].s<=a[1].sum && r + a[2].s <= a[2].sum){
                a[1].s+=r;a[2].s+=r;q[1].push(r);
                q[3].pop();
            }else break;
            continue;
        }
        if(q[3].empty()){
            int r=q[2].top();
            if(r+a[1].s<=a[1].sum){
                a[1].s+=r;q[1].push(r);
                q[2].pop();
            }else break;
            continue;
        }
        if(q[2].top()<q[3].top()){
            int r=q[2].top();
            if(r+a[1].s<=a[1].sum){
                a[1].s+=r;q[1].push(r);
                q[2].pop();
            }else break;
        }
        else{
            int r=q[3].top();
            if(r+a[1].s<=a[1].sum && r + a[2].s <= a[2].sum){
                a[1].s+=r;a[2].s+=r;q[1].push(r);
                q[3].pop();
            } else if(q[2].top()+a[1].s<=a[1].sum) {
            	r = q[2].top();
            	a[1].s+=r;q[1].push(r);
                q[2].pop();
			}
            else break;
        }
    }
    while(!q[1].empty())ans.push_back(q[1].top()),q[1].pop();
    while(!q[3].empty()){
        int r=q[3].top();
        if(r+a[2].s<=a[2].sum){
            a[2].s+=r;q[2].push(r);
            q[3].pop();
        }else break;
    }
    while(!q[2].empty())ans.push_back(q[2].top()),q[2].pop();
    while(!q[3].empty())ans.push_back(q[3].top()),q[3].pop();
    for(i=1;i<ans.size();i++)ans[i]+=ans[i-1];
    for(int j:ans)ANS+=j;
    if(ANS<tt)return 1;
    else return 0;
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>T;
    while(T--){
        if(!solve())cout<<"NO"<<'\n';
        else cout<<"YES"<<'\n';
    }
    return 0;
}
/*
1
3 100 150 175
1 100
2 3
2 1
50000
*/
