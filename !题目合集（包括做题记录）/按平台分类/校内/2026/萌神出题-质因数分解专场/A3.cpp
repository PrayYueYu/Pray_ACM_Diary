#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}

//大数乘法取模 (防止溢出)
//用龟速乘的话时间复杂度可能不行，但是下面这个函数精度可能不够
//视情况而定用哪个，或者直接开__int128 
ll multiply_mod(ll a, ll b, ll mod) {
    return (a * b - (ll)((long double)a / mod * b + 0.5) * mod + mod) % mod;
}

// 快速幂取模
ll ksm(ll x, ll y, ll mod) {
    ll ans = 1 % mod;
    x %= mod;
    while (y > 0) {
        if (y & 1) {
            ans = multiply_mod(ans, x, mod);
        }
        x = multiply_mod(x, x, mod);
        y >>= 1;
    }
    return ans;
}

// Miller-Rabin 素性测试使用的基
const int test_bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 31};
const int test_bases_count = 9;
//如果答案不对，这里可以再扩张一点

// Miller-Rabin 素性测试
bool is_prime(ll n) {
    if (n == 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    
    // 检查小素数
    for (int i = 0; i < test_bases_count; i++) {
        if (n == test_bases[i]) return true;
        if (n % test_bases[i] == 0) return false;
    }
    
    // 分解 n-1 = d * 2^s
    ll d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }
    
    // 对每个基进行测试
    for (int i = 0; i < test_bases_count; i++) {
        ll a = test_bases[i];
        ll x = ksm(a, d, n);
        if (x == 1 || x == n - 1) continue;
        
        bool composite = true;
        for (int j = 0; j < s - 1; j++) {
            x = multiply_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

// 随机数生成
ll get_random(ll n) {
    return (ll)rand() << 32 | rand();
}

// Pollard-Rho 算法的迭代函数
ll pollard_rho_function(ll x, ll c, ll mod) {
    return (multiply_mod(x, x, mod) + c) % mod;
}

// Pollard-Rho 算法实现
ll pollard_rho(ll n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    if (n % 5 == 0) return 5;
    
    while (true) {
        ll c = get_random(n - 1) % (n - 1) + 1;
        ll x = get_random(n) % n;
        ll y = x;
        ll d = 1;
        
        for (int cycle_size = 1; d == 1; cycle_size *= 2) {
            ll x_saved = x;
            for (int i = 0; i < cycle_size && d == 1; i++) {
                x = pollard_rho_function(x, c, n);
                y = pollard_rho_function(pollard_rho_function(y, c, n), c, n);
                d = __gcd(abs(x - y), n);
            }
            if (d != 1 && d != n) return d;
            x = x_saved;
        }
    }
}

vector<ll> factors;

// 分解质因数
void factorize(ll n) {
    if (n == 1) return;
    if (is_prime(n)) {
        factors.push_back(n);
        return;
    }
    
    ll divisor = pollard_rho(n);
    factorize(divisor);
    factorize(n / divisor);
}

int main() {
    srand(time(0));
    int T = read();
    while (T--) {
        ll n;
        cin >> n;
        factors.clear();
        factorize(n);
        sort(factors.begin(), factors.end());
        std::cout << factors[0] << '\n';
    }
    
    return 0;
}
