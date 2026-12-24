#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vi vector<ll>
#define vvi vector<vector<ll>>
#define nl '\n'
#include <chrono>
using namespace std;
int t;
// Everything Else thats new :D
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::pair<T, T> p){
    os<<p.first<<' '<<p.second<<endl;
    return os;
}
template <typename T> //custom output stream operator for vector
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec) {
    for (const auto& elem : vec) {
        os << elem << ' ';
    }
    return os;
}


template <typename T>
std::istream& operator>>(std::istream& is, std::vector<T>& vec){
    //of size n
    for(T& elem: vec){
        is>>elem;
    }
    return is;
}
const int mod = 1e9+7;
const int mxN = 2e5+5;
ll fact[mxN];
ll ifact[mxN];
void precomp(){
    fact[0] = 1;
    for(ll i = 1; i<mxN; i++){
        fact[i] = fact[i-1] * i;
        fact[i]%=mod;
    }
    auto find = [](ll x, ll mod) -> ll{
        //x^(mod-1) mod mod
        ll m = 1;
        ll f_mod = mod-2;
        //x* x^mod-2 = 1
        while(f_mod > 0){
            if(f_mod&1){
                m*=x;
                m%=mod;
            }
            f_mod>>=1;
            x*=x;
            x%=mod;
        }
        return m;
    };
    ifact[mxN-1] = find(fact[mxN-1], mod)%mod;
    for(int i = mxN-2; i>= 0; i--){
        //ifact[i+1] = (i+1!)-1 * i! (i+1) = 1 mod m
        ifact[i] = (ifact[i+1] * (i+1))%mod;
    }
}
void solve(){
    int n, m, q;
    cin>>n>>m>>q;
    vi a(n);
    cin>>a; //normal
    vi b(a.rbegin(), a.rend()); //reversed
    ll pa = 0;
    ll pb = 0;
    vi pref(n);
    for(int i = 0; i<n; i++){
        pa+=a[i];
        pb+=b[i];

        pref[i] = pa - pb;
    }
    map<ll, vector<ll>> mp;
    for(int i = 0; i<n; i++){
        mp[pref[i]].pb(i+1);
    }
    auto nck = [&](ll n, ll k) -> ll{ 
        //nck = n! * inv(k!) * inv(n-k!)
        if(k < 0 || k > n) return 0;
        return ((((fact[n] * ifact[k]) % mod ) * ifact[n-k]) % mod);
    };

    for(int i = 0; i<q; i++){
        int L, v;
        cin>>L>>v;
        int R = n - L + 1;
        if(R > L){
            v = -1*v;
        }else{
            swap(L, R);
        }
        //find the first one that is L-1
        auto it = lower_bound(all(mp[0]), L);
        
        auto it2 = lower_bound(all(mp[0]), R);
        ll amnt1 = it - mp[0].begin();
        ll amnt2 = mp[0].end()-it2;
        auto it3 = lower_bound(all(mp[v]), L);
        auto it4 = lower_bound(all(mp[v]), R);
        ll amnt3 = it4 - it3;
        ll n = amnt1+amnt2+amnt3;
        cout<<(nck(n-1, m-1)%mod)<<nl;
    }
}
int main(){
    #ifdef DEBUG
    auto start = std::chrono::high_resolution_clock::now();
    #endif
    precomp();
    cin>>t;
    while(t--){solve();}
    
    #ifdef DEBUG
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
    cout << "\n-----------------------------" << endl;
    cout << "Time taken: " << duration.count() << " milliseconds" << endl;
    return 0;
    #endif
}
