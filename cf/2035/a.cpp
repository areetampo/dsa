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
template<class T> void _print(stack <T> v) { stack<T> t; cerr << "[ "; while (!v.empty()) { _print(v.top()); cerr << " "; t.push(v.top()); v.pop(); } cerr << "]"; while (!t.empty()) { v.push(t.top()); t.pop(); } }
template<class T> void _print(queue <T> v) { queue<T> t; cerr << "[ "; while (!v.empty()) { _print(v.front()); cerr << " "; t.push(v.front()); v.pop(); } cerr << "]"; while (!t.empty()) { v.push(t.front()); t.pop(); } }
template<class T, class V> void _print(priority_queue <T> pq) { queue<int> q; cerr << "[ "; while (!pq.empty()) { _print(pq.top()); q.push(pq.top()); pq.pop(); cerr << " "; } cerr << "]"; while (!q.empty()) { pq.push(q.front()); q.pop(); } }
template<class T> void _print(unordered_set <T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(set <T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(multiset <T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T, class V> void _print(unordered_map <T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T, class V> void _print(map <T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }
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
  // if (!exponent) {
  //   return 1;
  // }
  // if (exponent == 1) {
  //   return base;
  // }
  // int temp = pow(base, exponent / 2);
  // return ((((exponent % 2 ? base : 1) * temp) % MOD) * temp) % MOD;
  int result = 1;
  while (exponent > 0) {
    if (exponent % 2 == 1) {
      result = (result * base) % MOD;
    }
    base = (base * base) % MOD;
    exponent /= 2;
  }
  return result;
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
pi getTwos(int n) {
  int count = 0;
  while (n % 2 == 0) {
    count++;
    n /= 2;
  }
  return { n, count };
}
inline void solve() {
  // int n; cin >> n;
  // vi v = inp(n);
  // f1r(i, n - 1, 0) {
  //   if (v[i] == v[i + 1] && v[n - 1 - i] != v[i] && v[i] != v[n - 1 - i + 1]) {
  //     swap(v[n - 1 - i], v[i]);
  //   }
  // }
  // int ans = 0;
  // f1(i, 0, n - 1) {
  //   if (v[i] == v[i + 1]) ans++;
  // }
  // cout << ans << endl;
  int n, m, r, c; cin >> n >> m >> r >> c;
  cout <<  (n - r) * m + (m - c) + (m - 1) * (n - r) << endl;
  // int n; cin >> n;
  // if (n == 2) {
  //   cout << 66 << endl;
  //   return;
  // }
  // if (n < 4) {
  //   cout << -1 << endl;
  //   return;
  // }
  // if (n % 2 == 0) {
  //   for (int i = 0; i < n; i++) {
  //     cout << 6;
  //   }
  // } else {
  //   cout << 363;
  //   for (int i = 0; i < n - 3; i++) {
  //     cout << 6;
  //   }
  // }
  // cout << endl;
  // int n; cin >> n;
  // vi v = inp(n);
  // stack<pi> s;
  // int sum = 0;
  // for (int& i : v) {
  //   // dbg(i);
  //   while (!s.empty()) {
  //     pi p = s.top(); int stackVal = p.ff, stackTwoPow = p.ss;
  //     // dbg(stackVal); dbg(stackTwoPow);
  //     if (stackVal > i) break;
  //     s.pop();
  //     i *= pow(2, stackTwoPow);
  //     // dbg(i);
  //     if (stackTwoPow > 0)
  //       sum -= ((stackVal * pow(2, stackTwoPow)) - stackVal);
  //   }
  //   sum += i;
  //   cout << sum % MOD << " ";
  //   // dbg(sum);
  //   // small_line();
  //   s.push(getTwos(i));
  //   // dbg(s);
  // }
  // cout << endl;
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