#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,i,a[200009],ans,kk,l,r,now;
struct nod{
	int val,id;
}b[200009];
bool cc(nod x,nod y){return x.val>y.val;}
struct cmp{
	bool operator()(nod x,nod y)const{
		return x.id<y.id;
	}
};
set<nod,cmp>s;
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	cin>>n;
	for(i=1;i<=n;i++)cin>>a[i],b[i]={a[i],i};
	sort(b+1,b+1+n,cc);
	s.insert(b[1]);s.insert({0,n+1});s.insert({0,0});
	for(i=2;i<=n;i++){
		s.insert(b[i]);
		auto L=s.lower_bound(b[i]);
		auto R=L;
		L--;
		if(L!=s.begin()){
			now=(*L).id;
			kk=abs(now-b[i].id);
			L--;l=now-(*L).id;L++;
			R++;r=(*R).id-b[i].id;R--;
			ans+=l*r*kk;
		}
		L++;
		R++;
		if((*R).id!=n+1){
			now=(*R).id;
			kk=abs(now-b[i].id);
			L--;l=b[i].id-(*L).id;L++;
			R++;r=(*R).id-now;R--;
			ans+=l*r*kk;
		}
		R--;
	}
	cout<<ans<<endl;
	return 0;
} 
