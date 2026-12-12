//distinct prime factors
vector<ll>primeFactors(ll n){
    vector<ll>factors;
    for(ll d=2; d*d<=n; d++){
        if(n%d == 0) factors.push_back(d);
        while(n%d == 0){
            n/=d;
        }
    }
    if(n>1){
        factors.push_back(n);
    }
    return factors;
}

vector<bool>PrimeBool(ll n){
    vector<bool>isPrime(n+1,true);
    isPrime[0]=false; isPrime[1]=false;

    for(ll i=2; i*i<=n; i++){
        if(isPrime[i]){
            for(ll j=i*i; j<=n; j+=i){
                isPrime[j]=false;
            }
        }
    }
    return isPrime;
}

ll binPow(ll a, ll b, ll M){
    ll res=1;
    while(b>0){
        if(b&1){
            res=(1LL*res*a)%M;
        }
        a=(1LL*a*a)%M;
        b>>=1;
    }
    return res;
}

int gcd(int a, int b, int& x, int& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int d = gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

bool find_any_solution(int a, int b, int c, int &x0, int &y0, int &g) {
    g = gcd(abs(a), abs(b), x0, y0);
    if (c % g) {
        return false;
    }

    x0 *= c / g;
    y0 *= c / g;
    if (a < 0) x0 = -x0;
    if (b < 0) y0 = -y0;
    return true;
}
