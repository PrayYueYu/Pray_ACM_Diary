#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+9;
struct nod{
	int a,b,c;
}a[N];
bool cmp(nod x,nod y){
	return x.b<y.b;
}
int n,i,lasb,lasc,ansb,ansc,ans;
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	cin>>n;
	for(i=1;i<=n;i++)cin>>a[i].a>>a[i].b>>a[i].c;
	sort(a+1,a+1+n,cmp);
	for(i=1;i<=n;i++){
		int f=-1e18,g=-1e18;
		int x,y,z;
		if(i+2<=n&&a[i].b==a[i+1].b&&a[i+1].b==a[i+2].b){
			ansb=ansc=-1e18;
			break;
		}
		else if(i+1<=n&&a[i].b==a[i+1].b){
			if(a[i].c>a[i+1].c)swap(a[i],a[i+1]);
			x=a[i].c-a[i+1].a;
			y=a[i+1].c-a[i].a;
			if(a[i+1].a>=lasb)f=max(f,ansb+x);
			if(a[i+1].a>=lasc)f=max(f,ansc+x);
			if(a[i].a>=lasb)g=max(g,ansb+y);
			if(a[i].a>=lasc)g=max(g,ansc+y);
			lasb=a[i].c;lasc=a[i+1].c;
			ansb=f;ansc=g;i++;
		}
		else{
			z=a[i].c-a[i].a;
			y=a[i].c-a[i].b;
			x=a[i].b-a[i].a;
			if(a[i].a>=lasc){
				f=max(ansb,ansc)+x;
				g=max(ansb,ansc)+z;
			}
			else if(a[i].a>=lasb&&a[i].a<lasc){
				if(a[i].b>=lasc){
					f=ansb+x;
					g=max(ansb+z,ansc+y);
				}
				else{
					f=ansb+x;
					g=ansb+z;
				}
			}
			else{
				if(a[i].b>=lasc){
					f=-1e18;
					g=max(ansb+y,ansc+y);
				}
				else{
					f=-1e18;
					g=ansb+y;
				}
			}
			lasb=a[i].b;lasc=a[i].c;
			ansb=f;ansc=g;
		}
	}
	ans=max(ansb,ansc);
	if(ans<0)cout<<"-1"<<endl;
	else cout<<ans<<endl;
	return 0;
}
