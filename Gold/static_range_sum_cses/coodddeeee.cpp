#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#ifdef LOCAL
#define debug(x) cout << #x << " is " << x << endl;
#define debugVec(x) cout << #x << ": "; for(auto moo : x) cout << moo << ' '; cout << endl;
#define debug2d(x) cout << #x << ":\n"; for(auto moo : x){for(auto mooo : moo) cout << mooo << ' ';cout << endl;}
#define printLocal(x) cout << x << '\n';
#else
#define debug(x)
#define debugVec(x)
#define debug2d(x)
#define printLocal(x)
#endif
int main(){
	ll n,q;
	cin >> n >> q;
	vector<ll> ps(n+1,0);
	for(ll i = 1; i <= n; ++i){
		ll x;
		cin >> x;
		ps[i] = ps[i-1] + x;
	}
	while(q--){
		ll l,r;
		cin >> l >> r;
		cout << ps[r] - ps[l-1] << endl;;
	}
}
