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
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec){
    for(const auto& elem : vec){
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

const int mxN = 2e5;
vi arr(mxN);

void precomp(){
    arr[0] = 0;
    for(int i = 1; i<mxN; i++){
        arr[i] = arr[i-1] + i;
    }
}

void solve(){
    int a,b;
    cin>>a>>b;

    //the target is going to be of 1+2+3+4+5... some sort of target which n*N+1/2
    auto it = lower_bound(all(arr), (a+b));
    if(*it != a+b){
        --it;
    }

    ll target = *it;
    string ans = "";

    //we know that a+b <= target
    //thus if we have b = 0 a = target
    bool flag = false;

    pair<int, int> mn = {(a-b+target)/2, (b-a+target)/2};

    if(0>mn.first || mn.first > a || mn.second<0 || mn.second > b){
        //this is where i have to do all one distance
        if(target - mn.second > target-mn.first){
            ll amnt = std::distance(arr.begin(), it);
            for(int i = 0; i<amnt; i++){
                ans+="X";
            }
        }else{
            ll amnt = std::distance(arr.begin(), it);

            for(int i = 0; i<amnt; i++){
                ans+="Y";
            }
        }
        cout<<ans<<nl;
        return;
    }

    auto dst = [&](pair<int, int> mn) -> ll{
        return (mn.first - a) * (mn.first - a) 
             + (mn.second - b) * (mn.second - b);
    };

    ll amnt = std::distance(arr.begin(), it);

    string X = mn.first > mn.second ? "X" : "Y";
    string Y = mn.first > mn.second ? "Y" : "X";

    auto it2 = lower_bound(all(arr), min(mn.first, mn.second));
    if(*it2 != min(mn.first, mn.second)){
        --it2;
    }

    ll target2 = *it2;
    ll skip = min(mn.first, mn.second) - target2;
    ll dst2 = std::distance(arr.begin(), it2);

    if(skip == 0){
        for(int i = 0; i<amnt - dst2; i++){
            ans+=X;
        }
        for(int i = 0; i<dst2; i++){
            ans+=Y;
        }
    }else{
        for(int i = 0; i<amnt - dst2 - 1; i++){
            ans+=X;
        }
        for(int i = 0; i<dst2 + 1; i++){
            if(i == skip){
                ans+=X;
            }else{
                ans+=Y;
            }
        }
    }

    cout<<ans<<nl;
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
