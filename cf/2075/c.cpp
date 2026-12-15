#include <bits/stdc++.h>
using namespace std;
#define i32 int32_t
#define i64 int64_t
#define u32 uint32_t
#define u64 uint64_t
#define f32 float
#define f64 double
#define f80 long double
typedef vector<i64> vi;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<vi> vvi;
typedef pair<i64, i64> pi;
typedef tuple<i64, i64, i64> ti;
typedef pair<char, char> pc;
typedef vector<pi> vpi;
typedef vector<vpi> vvpi;
template <class T>
using pq = priority_queue<T>;
template <class T>
using pqg = priority_queue<T, vector<T>, greater<T>>;
template <typename T, typename S> void smin(S& a, const T& b) { if (a > b) a = b; }
template <typename T, typename S> void smax(S& a, const T& b) { if (a < b) a = b; }
int total_test_cases;
const int dir[5] = { 1, 0, -1, 0, 1 };
const i32 MOD = 1000000007, MOD1 = 998244353;
#define FOR(i, x, y) for (int i = x; i < y; i++)
#define FOR1(i, x, y, inc) for (int i = x; i < y; i += inc)
#define FOR2(i, x, y, exp) for (int i = x; i < y; i++) {exp}
#define FORR(i, x, y) for (int i = x; i >= y; i--)
#define FORR1(i, x, y, dec) for (int i = x; i >= y; i -= dec)
#define FORR2(i, x, y, exp) for (int i = x; i >= y; i--) {exp}
#define trav(a, b) for (auto& a : b)
#define ff first
#define ss second
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define allr(x) (x).rbegin(), (x).rend()
#define yes cout << "Yes\n";
#define no cout << "No\n";
#ifndef ONLINE_JUDGE
#define dbg(...) cerr << #__VA_ARGS__ << " ", _print(__VA_ARGS__), cerr << "\n";
#else
#define dbg(...)
#endif
template<typename T>
void _print(T t) { cerr << t; }
template<typename T, typename... Args>
void _print(T t, Args... args) { cerr << t << ", "; _print(args...); }
template<class T, class V> void _print(pair <T, V> p) { cerr << "{"; _print(p.ff); cerr << ","; _print(p.ss); cerr << "}"; }
template<class T> void _print(vector <T> v) { cerr << "[ "; trav(i, v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(vector<vector<T>> v) { trav(i, v) { cerr << endl; _print(i); } }
template<class T> void _print(queue<T> q) { vector<T> t; cerr << "[ "; while (!q.empty()) { _print(q.front()); cerr << " "; t.pb(q.front()); q.pop(); } cerr << "]"; trav(i, t) q.push(i); }
template<class T> void _print(pq<T> pq) { vector<T> t; cerr << "[ "; while (!pq.empty()) { _print(pq.top()); cerr << " "; t.pb(pq.top()); pq.pop(); } cerr << "]"; trav(i, t) pq.push(i); }
template<class T> void _print(pqg<T> pq) { vector<T> t; cerr << "[ "; while (!pq.empty()) { _print(pq.top()); cerr << " "; t.pb(pq.top()); pq.pop(); } cerr << "]"; trav(i, t) pq.push(i); }
template<class T> void _print(unordered_set <T> v) { cerr << "[ "; trav(i, v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(set <T> v) { cerr << "[ "; trav(i, v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(multiset <T> v) { cerr << "[ "; trav(i, v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T, class V> void _print(unordered_map <T, V> v) { cerr << "[ "; trav(i, v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T, class V> void _print(map <T, V> v) { cerr << "[ "; trav(i, v) { _print(i); cerr << " "; } cerr << "]"; }
inline void small_line() { cerr << "--------------------\n"; }
inline void big_line() { cerr << "------------------------------------------\n"; }
template <class T = i64> vector<T> inp(i64 n) { vector<T> v(n); FOR(i, 0, n) cin >> v[i]; return v; }
template <class T = i64> vector<vector<T>> inpM(i64 n, i64 m) { vector<vector<T>> v; FOR(i, 0, n) v.pb(inp(m)); return v; }
template <class T = i64, class S = i64> vector<pair<T, S>> inpPairs(i64 n) { vector<pair<T, S>> v(n); FOR(i, 0, n) { cin >> v[i].ff >> v[i].ss; } return v; }
i64 power(i64 base, i64 exponent) { i64 result = 1; while (exponent > 0) { if (exponent % 2 == 1) { result = (result * base) % MOD; } base = (base * base) % MOD; exponent /= 2; } return result; }
i64 sqrt(i64 x) { i32 i = 0, j = INT_MAX; while (i < j) { i64 mid = (j - i) / 2 + i; if (mid * mid <= x) { i = mid + 1; } else { j = mid; } } return i - 1; }
/********************************************************/

i64 n, N = 2 * 1e5, m, k, x; vi a;
vi cache(N + 1, 0);
void precompute() {

}
inline void input(int t) {
  cin >> n >> m;
  a = inp(m);
  // a.resize(n);
  // for (int i = 0; i < n; i++) {
  //   string s; cin >> s;
  //   a[i] = s;
  // }
  if (total_test_cases - t + 1 == 629) {
    // cout << x << "_" << n << "_" << m << "\n"; return;
  }
};
i64 y(i64 x, i64 r) {//-1e9 <= x <= 1e9, 1 <= r <= m
  //circly eq-> (y = 0)
  //(X - x)^2 + (Y - y)^2 <= r^2
  //Y^2 <= r^2 - (X - x)^2
  //Y^2 >= 0
  //0 <= r^2 - (X - x)^2 <= Y^2
  //-sqrt(r^2 - (X - x)^2) <= Y <= sqrt(r^2 - (X - x)^2)
  //total 2 * sqrt(r^2 - (X - x)^2) + 1 values of Y for this x, +1 for Y = 0
}
i64 factorial(i64 n) {
  if (n <= 1) return n;
  if (cache[n] != 0) return cache[n];
  return cache[n] = (n * factorial(n - 1)) % MOD;
}
inline void solve() {
  sort(all(a));
  vi t(m, min(0ll, a[m - 1] - n + 1));
  for (int i = m - 2; i >= 0; i--) {
    t[i] = min(0ll, t[i + 1] + a[i] - n + 1);
  }
  // dbg(a);
  // dbg(t);
  i64 r = 0;
  // a[i] <= n
  i64 mn = n - a[m - 1];//smallest num of fences possible out of 2 seq of fences
  // int ub = *lower_bound(a.begin(), a.end(), n - mn);
  // unordered_map<i64, i64> mp = {{a[m - 1], 1}};
  for (int i = m - 2; i >= 0; i--) {
    if (a[i] < mn) break;
    // mp[a[i]]++;
    int lb = lower_bound(a.begin() + i + 1, a.end(), n - a[i]) - a.begin();
    // dbg(i, lb);
    // dbg(a[i] * (m - lb) + t[lb]);
    // small_line();
    r += a[i] * (m - lb) + t[lb];
  }
  i64 c = count(all(a), n);
  if (c > 1) r -= c * (c - 1) / 2;
  cout << r * 2 << "\n";
}
/********************************************************/
i32 main() {
  ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#ifndef ONLINE_JUDGE
  freopen("err.txt", "w", stderr);
#endif
  clock_t clock_start = clock();
  big_line();
  precompute();
  i32 t = 1;
  cin >> t;
  total_test_cases = t;
  while (t) {
    input(t--);
    solve();
    big_line();
  }
  clock_t clock_end = clock();
  cerr << "Time: " << (double)(clock_end - clock_start) / CLOCKS_PER_SEC << "s";
  return 0;
}