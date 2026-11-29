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
template <typename Func>
struct RUPQSegtree{
	ll n;
	Func op;
	vector<ll> st;
	ll ident;
	RUPQSegtree(ll size, ll id, Func operation) : n(size), ident(id), op(operation){
		st.assign(2*nextPow(n+1), id);
	}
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
	void update(ll left, ll right, ll val){
		left += nextPow(n+1); right += nextPow(n+1);
		while(left <= right){
			if(left%2){
				st[left] = op(st[left], val);
				++left;
			}
			if(!(right%2)){
				st[right] = op(st[right], val);
				--right;
			}
			left = p(left);
			right = p(right);
		}
	}
	ll query(ll pos){
		pos += nextPow(n+1);
		ll ans = st[pos];
		while(pos > 1){
			pos = p(pos);
			ans = op(ans, st[pos]);
		}
		return ans;
	}
};
vector<ll> multiETT, enter, leave, parent;
vector<set<ll>> edges;
void dfs(ll cur){
	ll par = parent[cur];
	multiETT.push_back(cur);
	enter[cur] = multiETT.size()-1;
	for(ll child : edges[cur]) if(child != par){
		parent[child] = cur;
		dfs(child);
		multiETT.push_back(cur);
	}
	leave[cur] = multiETT.size()-1;
}

void depthUpdate(ll cur, auto& d){
	for(ll child : edges[cur]) if(child != parent[cur]){
		d.update(enter[child], leave[child], d.query(cur));
		depthUpdate(child, d);
	}
}
int main(){
	ll n,q;
	cin >> n >> q;
	enter.resize(n);
	leave.resize(n);
	parent.resize(n);
	edges.resize(n);
	vector<ll> cost(n);
	for(ll i = 0; i < n; ++i){
		ll x;
		cin >> x;
		cost[i] = x;
	}
	for(ll i = 0; i < n-1; ++i){
		ll a,b;
		cin >> a >> b;
		--a;
		--b;
		edges[a].insert(b);
		edges[b].insert(a);
	}
	dfs(0);
	RUPQSegtree d(multiETT.size(), 0, [](ll a, ll b){return a+b;}); //updates depth in a range
	depthUpdate(0, d);
	for(ll i = 0; i < n; ++i){
		d.update(enter[i], leave[i], cost[i]);
	}
	while(q--){
		ll type;
		cin >> type;
		if(type == 2){
			ll node;
			cin >> node;
			--node;
			cout << d.query(enter[node]) << endl;
		}else{
			ll s,x;
			cin >> s >> x;
			--s;
			d.update(enter[s], leave[s], x-cost[s]);
			cost[s] = x;
		}
	}
}
