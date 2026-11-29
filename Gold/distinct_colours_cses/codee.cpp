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
vector<set<ll>> edges;
vector<ll> ans, col;
set<ll>* dfs(ll cur, ll par){
	set<ll>* merged = new set<ll>;
	for(ll next : edges[cur]) if(next != par){
		debug(cur);
		debug(next);
		set<ll>* child = dfs(next, cur);
		if(child->size() > merged->size()) swap(merged, child);
		for(ll x : *child) merged->insert(x);
		debugVec(*child);
		debugVec(*merged);
		delete child;
	}
	merged->insert(col[cur]);
	ans[cur] = merged->size();
	return merged;
}
int main(){
	ll n;
	cin >> n;
	col.resize(n);
	ans.resize(n);
	edges.resize(n);
	for(ll i = 0; i < n; ++i) cin >> col[i];
	for(ll i = 0; i < n-1; ++i){
		ll a,b;
		cin >> a >> b;
		--a;
		--b;
		edges[a].insert(b);
		edges[b].insert(a);
	}
	set<ll>* root = dfs(0,-1);
	delete root;
	for(ll i = 0; i < n; ++i) cout << ans[i] << ' ';
	cout << endl;
}
