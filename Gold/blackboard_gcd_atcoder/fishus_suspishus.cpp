#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#ifdef LOCAL
#define debug(x) cout << #x << " is " << x << endl;
#define debugVec(x) cout << #x << ": "; for(auto moo : x) cout << moo << ' '; cout << endl;
#define debug2d(x) cout << #x << ":\n"; for(auto moo : x){for(auto mooo : moo) cout << mooo << ' ';cout << endl;}
#define printLocal(x) cout << x << endl;
#else
#define debug(x)
#define debugVec(x)
#define debug2d(x)
#define printLocal(x)
#endif
int main(){
	ll n;
	cin >> n;
	vector<ll> a, prefgcd(n+1,0), sufgcd(n+1,0);
	for(ll i = 0; i < n; ++i){
		ll x;
		cin >> x;
		a.push_back(x);
	}
	for(ll i = 1; i <= n; ++i){
		debug(i);
		prefgcd[i] = gcd(prefgcd[i-1], a[i-1]);
		sufgcd[n-i] = gcd(sufgcd[n-i+1], a[n-i]);
	}
	printLocal("fishus malishus");
	ll maxx = 0;
	for(ll i = 0; i < n; ++i){
		maxx = max(maxx, gcd(prefgcd[i], sufgcd[i+1]));
	}
	cout << maxx << endl;
}
