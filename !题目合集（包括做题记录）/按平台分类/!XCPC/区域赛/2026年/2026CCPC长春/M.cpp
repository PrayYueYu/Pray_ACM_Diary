#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,M,i,j,mid,l,r,a[8009],f[1000009],gg,ans;
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n>>M;
    for(i=1;i<=n;i++)cin>>a[i];
    for(mid=1;mid<=n;mid++){
        gg=0;
        for(l=mid-1,r=mid+1;l>=1&&r<=n;l--,r++){
            gg=__gcd(gg,abs(a[r]-a[l]));
            if(gg==1)break;
            f[gg]++;
        }
    }
    for(mid=1;mid<=n;mid++){
        gg=0;
        for(l=mid,r=mid+1;l>=1&&r<=n;l--,r++){
            gg=__gcd(gg,abs(a[r]-a[l]));
            if(gg==1)break;
            f[gg]++;
        }
    }
    for(i=2;i<=M;i++)for(j=0;j<=M;j+=i)ans+=f[j];
    cout<<ans<<endl;
    return 0;
}
/*
4 5
5 4 1 2
5 4
1 3 2 4 3
*/
