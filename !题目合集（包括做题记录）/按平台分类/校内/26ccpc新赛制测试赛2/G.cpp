#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,i,a[209];
int ask(int x){
	int y;
	cout<<"? "<<x<<endl;
	cin>>y;return y;
}
void dfs(int l,int r){
	if(l==r)a[i]=l+1;
	else if(l+1==r){
		if(ask(r)>=i)a[i]=l+1;
		else a[i]=r+1;
	}
	else{
		int mid=(l+r)/2;
		if(ask(mid)>=i)dfs(l,mid);
		else dfs(mid,r);
	}
}
signed main(){
	cin>>n;
	for(i=1;i<=n;i++)dfs(-1,1e18);
	cout<<"! ";
	for(i=1;i<=n;i++){
		cout<<a[i];
		if(i==n)cout<<endl;
		else cout<<' ';
	}
	return 0;
} 
