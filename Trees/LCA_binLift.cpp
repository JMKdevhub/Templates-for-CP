#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll getLCA(ll a, ll b, vector<vector<ll>>&binLift, vector<ll>&depth){
    if(a==b) return a;
    if(depth[a]>depth[b]) swap(a,b);

    ll diff=depth[b]-depth[a];

    for(ll i=0; i<20; i++){
        if((1LL<<i)&diff){
            b=binLift[b][i];
        }
    }

    if(a==b) return a;
    //now, a & b are at equal depth

    for(ll i=19; i>=0; i--){
        ll t1=binLift[a][i];
        ll t2=binLift[b][i];

        if(t1!=t2){
            a=t1; b=t2;
        }
    }

    return binLift[a][0];
}

void dfs(ll node, ll par, vector<vector<ll>>&adjLs, vector<vector<ll>>&binLift, vector<ll>&depth){
    if(par!=-1) depth[node]=depth[par]+1;
    binLift[node][0]=par;

    for(ll i=1; i<20; i++){
        if(binLift[node][i-1]!=-1){
            binLift[node][i]=binLift[binLift[node][i-1]][i-1];
        }
    }

    for(auto it:adjLs[node]){
        if(it!=par){
            dfs(it,node,adjLs,binLift,depth);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n,q; cin>>n>>q;
    vector<ll>parent(n+1,-1);
    for(ll i=0; i<n-1; i++){
        ll x; cin>>x;
        parent[i+2]=x;
    }

    ll jumps=20;
    vector<vector<ll>>binLift(n+1,vector<ll>(jumps,-1));
    vector<vector<ll>>adjLs(n+1);
    vector<ll>depth(n+1,0);

    for(ll i=2; i<=n; i++){
        adjLs[i].push_back(parent[i]);
        adjLs[parent[i]].push_back(i);
    }

    dfs(1,-1,adjLs,binLift,depth);

    for(ll i=0; i<q; i++){
        ll a,b; cin>>a>>b;
        cout<<getLCA(a,b,binLift,depth)<<'\n';
    }
}