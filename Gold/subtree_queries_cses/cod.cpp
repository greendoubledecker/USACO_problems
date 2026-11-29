//Cod: >[;;;;;))'>
//oops thats a spaceship
//nevermind...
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
ll n;
vector<ll> st;
ll l(ll node){
	return node*2;
}
ll r(ll node){
	return node*2+1;
}
ll p(ll node){
	return node/2;
}
ll nextPow(ll x){
	ll ans = 1;
	while(ans < x) ans <<= 1;
	return ans;
}
ll query(ll left, ll right){
	left += nextPow(2*n); right += nextPow(2*n);
	ll ans = 0;
	while(left <= right){
		if(left%2){
			ans += st[left];
			++left;
		}
		if(!(right%2)){
			ans += st[right];
			--right;
		}
		left = p(left);
		right = p(right);
	}
	return ans;
}
void update(ll pos, ll val){
	pos += nextPow(2*n);
	st[pos] = val;
	while(pos > 1){
		pos = p(pos);
		st[pos] = st[l(pos)] + st[r(pos)];
	}
}
vector<set<ll>> edges;//keep a segtree storing the sum of any range in the array merged //to update, just update both locations
vector<ll> merged;
vector<ll> enter,leave;
void dfs(ll node, ll par){
	enter[node] = merged.size();
	merged.push_back(node);
	for(ll i : edges[node])if(i != par){
		dfs(i,node);
	}
	leave[node] = merged.size();
	merged.push_back(node);
}
int main(){
	ll q;
	cin >> n >> q;
	st.resize(nextPow(4*n)); //merged has size 2n
	edges.resize(n);
	enter.resize(n);
	leave.resize(n);
	vector<ll> v(n);
	for(ll i = 0; i < n; ++i){
		cin >> v[i];
	}
	for(ll i = 0; i < n-1; ++i){
		ll a,b;
		cin >> a >> b;
		--a;
		--b;
		edges[a].insert(b);
		edges[b].insert(a);
	}
	dfs(0,-1);
	for(ll s = 0; s < n; ++s){
		ll x = v[s];
		debug(enter[s]);
		debug(x);
		update(enter[s], x);
		update(leave[s], x);
	}
	//boilerplate above
	debugVec(enter);
	debugVec(leave);
	debugVec(merged);
	while(q--){
		debugVec(st);
		ll type;
		cin >> type;
		if(type == 1){
			ll s,x;
			cin >> s >> x;
			--s;
			update(enter[s], x);
			update(leave[s], x);
		}else{
			ll s;
			cin >> s;
			--s;
			cout << query(enter[s], leave[s])/2 << endl;
		}
	}
}
