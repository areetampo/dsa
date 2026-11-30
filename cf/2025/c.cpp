#include <bits/stdc++.h>
using namespace std;
#define MOD 1000000007
#define int long long
#define double long double
typedef unsigned long long ull;
typedef vector<int> vi;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<vi> vvi;
typedef pair<int, int> pi;
typedef tuple<int, int, int> ti;
typedef pair<char, char> pc;
typedef vector<pi> vpi;
typedef vector<vpi> vvpi;
template <class T>
using pq = priority_queue<T>;
template <class T>
using pqg = priority_queue<T, vector<T>, greater<T>>;
template <typename T, typename S> void smin(S& a, const T& b) { if (a > b) a = b; }
template <typename T, typename S> void smax(S& a, const T& b) { if (a < b) a = b; }
#define f1(i, x, y) for (int i = x; i < y; i++)
#define f1r(i, y, x) for (int i = y - 1; i >= x; i--)
#define trav(a, x) for (auto &a : x)
#define ff first
#define ss second
#define pb push_back
#define ppb pop_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define yes cout << "Yes" << endl;
#define no cout << "No" << endl;
#ifndef ONLINE_JUDGE
#define dbg(x) std::cerr << #x << " "; _print(x); std::cerr << endl;
#else
#define dbg(x)
#endif
template<class T> void _print(T t) { cerr << t; }
template<class T, class V> void _print(pair <T, V> p) { cerr << "{"; _print(p.ff); cerr << ","; _print(p.ss); cerr << "}"; }
template<class T> void _print(vector <T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(vector <vector <T>> v) { trav(a, v) { cerr << endl; _print(a); } }
template<class T> void _print(unordered_set <T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(set <T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(multiset <T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T, class V> void _print(unordered_map <T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T, class V> void _print(map <T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void __print(T t) { cout << t; }
template<class T> void __printE(T t) { cout << t << endl; }
template<class T> void __printS(T t) { cout << t << " "; }
void __E() { cout << endl; }
void small_line() { cerr << "--------------------" << endl; }
void big_line() { cerr << "------------------------------------------" << endl; }
template <class T>
vector<T> inp(T n) {
  vector<T> v(n);
  f1(i, 0, n) cin >> v[i];
  return v;
}
template <class T>
vector<vector<T>> inpM(int n, int m) {
  vector<vector<T>> v;
  f1(i, 0, n) v.pb(inp(m));
  return v;
}
template <class T, class S>
vector<pair<T, S>> inpCoordinates(int n) {
  vector<pair<T, S>> v(n);
  f1(i, 0, n) {
    cin >> v[i].ff >> v[i].ss;
  }
  return v;
}
template <class T>
vector<vector<T>> inpAdjListUnweighted(bool undirected) {
  int n;
  cin >> n;
  vector<vector<T>> v(n);
  while (n--) {
    T x, y;
    cin >> x >> y;
    v[x].pb(y);
    if (undirected) {
      v[y].pb(x);
    }
  }
  return v;
}
template <class T>
vector<vector<T>> inpAdjMatrixUnweighted(bool undirected) {
  int n;
  cin >> n;
  vector<vector<T>> v(n, vector<T>(n, 0));
  while (n--) {
    T x, y;
    cin >> x >> y;
    v[x][y] = 1;
    if (undirected) {
      v[y][x] = 1;
    }
  }
  return v;
}
template <class T>
vector<vector<pair<T, T>>> inpAdjListWeighted(bool undirected) {
  int n;
  cin >> n;
  vector<vector<pair<T, T>>> v(n);
  while (n--) {
    T x, y, w;
    cin >> x >> y >> w;
    v[x].pb({ y, w });
    if (undirected) {
      v[y].pb({ x, w });
    }
  }
  return v;
}
template <class T>
vector<vector<T>> inpAdjMatrixWeighted(bool undirected, T placeholderForNoEdgeWt) {
  int n;
  cin >> n;
  vector<vector<T>> v(n, vector<T>(n, placeholderForNoEdgeWt));
  while (n--) {
    T x, y, w;
    cin >> x >> y >> w;
    v[x][y] = w;
    if (undirected) {
      v[y][x] = w;
    }
  }
}
int gcdExtended(int a, int b, int* x, int* y) {
  if (a == 0) {
    *x = 0, * y = 1;
    return b;
  }
  int x1, y1;
  int gcd = gcdExtended(b % a, a, &x1, &y1);
  *x = y1 - (b / a) * x1;
  *y = x1;
  return gcd;
}
int modInverse(int b, int m) {
  int x, y;
  int g = gcdExtended(b, m, &x, &y);
  if (g != 1) {
    return -1;
  }
  return (x % m + m) % m;
}
int modDiv(int a, int b, int m = MOD) {
  return (int)(modInverse(b, m) * (a % m) % m);
}
int pow(int base, int exponent) {
  if (!exponent) {
    return 1;
  }
  if (exponent == 1) {
    return base;
  }
  int temp = pow(base, exponent / 2);
  return (exponent % 2 ? base : 1) * temp * temp;
}
int sqrt(int x) {
  int i = 0, j = INT_MAX;
  while (i < j) {
    int mid = (j - i) / 2 + i;
    if (mid * mid <= x) {
      i = mid + 1;
    } else {
      j = mid;
    }
  }
  return i - 1;
}

/********************************************************/
#define MAXN 1001
vector<vector<long long>> C(MAXN, vector<long long>(MAXN, 0));
int f = 0;
void precompute() {
  if (f == 1) return;
  f = 1;
  for (int n = 0; n < MAXN; ++n) {
    C[n][0] = 1;
    C[n][n] = 1;
    for (int k = 1; k < n; ++k) {
      C[n][k] = (C[n][k - 1] + C[n - 1][k - 1]) % MOD;
    }
  }
}
inline void solve() {
  // precompute();
  // int t; cin >> t;
  // vector<int> ns(t), ks(t);
  // int max_n = 0;
  // for (int i = 0; i < t; ++i) {
  //   cin >> ns[i];
  //   if (ns[i] > max_n) max_n = ns[i];
  // }
  // for (int i = 0; i < t; ++i) {
  //   cin >> ks[i];
  // }

  // // Using 2-row DP array to compute coefficients up to max_n
  // vector<vector<long long>> C(2, vector<long long>(max_n + 1, 0));
  // C[0][0] = 1;

  // for (int n = 1; n <= max_n; ++n) {
  //   C[n % 2][0] = 1;
  //   C[n % 2][n] = 1;
  //   for (int k = 1; k < n; ++k) {
  //     C[n % 2][k] = (C[n % 2][k - 1] + C[(n - 1) % 2][k - 1]) % MOD;
  //   }
  // }

  // for (int i = 0; i < t; ++i) {
  //   int n = ns[i];
  //   int k = ks[i];
  //   cout << C[n % 2][k] << '\n';
  // }
  int n, k; cin >> n >> k;
  vi v = inp(n);
  map<int, int> m; for (int& i : v) m[i]++;
  vpi x(all(m));
  dbg(x);
  int res = 0, i = 0;
  //find max value in widow of size == min(d, diff > 1 appears first)
  while (i < x.size()) {
    dbg(i);
    int j = i;
    while (j + 1 < x.size() && x[j + 1].ff - x[j].ff == 1) j++;
    dbg(j);
    //find window of size k with max value in subarray i to j;
    int sum = 0, w = min(k, j - i + 1); dbg(w);
    for (int m = i; m < i + w; m++) sum += x[m].ss;
    dbg(sum);
    res = max(sum, res);
    for (int m = i + 1; m <= j - w + 1; m++) {
      sum = sum - x[m - 1].ss + x[m + w - 1].ss;
      dbg(sum);
      res = max(res, sum);
    }
    i = j + 1;
    small_line();
  }
  cout << res << endl;
}

/********************************************************/
#undef int
int main() {
#ifndef ONLINE_JUDGE
  freopen("err.txt", "w", stderr);
#endif
  big_line();
  // vi c = { 22,23,45,35,38,23,16,28,30 };
  // vi v = { 1,6,1 };
  // vs s = { "abdef", "abc", "d", "def", "ef" };
  // vector<vs> sx = { {"", ""}, {"", ""} };
  int t = 1;
  cin >> t;
  while (t--) solve();

  big_line();
  return 0;
}