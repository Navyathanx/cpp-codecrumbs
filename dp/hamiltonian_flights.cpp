#include<bits/stdc++.h>
using namespace std;

typedef int in;
#define int long long int
typedef vector<int> vi;
typedef vector<vi> vvi;
#define pb push_back
#define all(v) v.begin(), v.end()
#define rep(i,n) for(int i=0;i<n;i++)

const int MOD = 1e9 + 7;

void solve(){

    int n, m;
    cin >> n >> m;

    // adj[a][b] = 1 means there is a flight a -> b
    vvi adj(n, vi(n, 0));

    rep(i, m){

        int a, b;
        cin >> a >> b;

        a--;
        b--;

        adj[a][b] = 1;
    }

    // dp[mask][j] =
    // number of ways to visit exactly the cities in mask
    // and end at city j

    vvi dp(1LL << n, vi(n, 0));

    // Start at city 0
    dp[1][0] = 1;

    for(int mask = 2; mask < (1LL << n); mask++){

        // City 0 must be visited
        if(!(mask & 1))
            continue;

        for(int j = 0; j < n; j++){

            // j must be in mask
            if(!(mask & (1LL << j)))
                continue;

            // We want to reach j.
            // Remove j from the current mask.
            int previousMask = mask ^ (1LL << j);

            for(int k = 0; k < n; k++){

                // k must be in previousMask
                // and there must be an edge k -> j
                if((previousMask & (1LL << k)) && adj[k][j]){

                    dp[mask][j] += dp[previousMask][k];

                    dp[mask][j] %= MOD;
                }
            }
        }
    }

    cout << dp[(1LL << n) - 1][n - 1] << "\n";
}

in main(){
    int tt=1;
    // cin>>tt;
    while(tt--) solve();
}