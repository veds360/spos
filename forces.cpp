#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
	// your code goes here
	ll t;
	cin>>t;
	for(ll k=0;k<t;k++){
	    ll n;
	    cin>>n;
	    vector<ll>numss(n,0);
	    for(ll i=0;i<n;i++){
	        cin>>numss[i];
	    }
	    ll i=0;
	    ll start=numss[0];
	    while(i<n && numss[i]==start){
	        i++;
	    }
	    long long ans=0;
	    ans+=(i)/2;
	    
	    if(i>=n){
	        cout<<ans<<endl;
	    }
	    else{
	        ll j=n-1;
	        ll end=numss[j];
	        while(j>=0 && numss[j]==end){
	            j--;
	        }
	        
	        ans+=(n-1-j)/2;
	        if(j==i-1){
	            cout<<ans<<endl;
	        }
	        else{
	            ll curr=numss[i];
	            while(i<=j){
	                ll l=i;
	                while(l<=j && numss[l]==curr){
	                    l++;
	                }
	                ll cnt=l-i;
	                if(l-i==0){
	                    ans+=1;
	                    i=l;
	                    curr=numss[i];
	                }
	                else if((l-i)%2){
	                    ll diff=cnt-1;
	                    diff=diff/2;
	                    ans+=1+diff;
	                    i=l;
	                    curr=numss[i];
	                }
	                else{
	                    ll diff=cnt-2;
	                    diff/=2;
	                    ans+=3+diff;
	                    i=l;
	                    curr=numss[i];
	                }
	            }
	            cout<<ans<<endl;
	        }
	    }
	}
}
