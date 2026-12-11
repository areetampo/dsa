#include <bits/stdc++.h>
using namespace std;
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
const int MOD = 1000000007;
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
#define dbg(...) cerr << #__VA_ARGS__ << " ", _print(__VA_ARGS__), cerr << endl;
#else
#define dbg(...)
#endif
template<typename T>
void _print(T t) { cerr << t; }
template<typename T, typename... Args>
void _print(T t, Args... args) { cerr << t << ", "; _print(args...); }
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
int power(int base, int exponent) {
  // if (!exponent) {
  //   return 1;
  // }
  // if (exponent == 1) {
  //   return base;
  // }
  // int temp = power(base, exponent / 2);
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
inline void solve() {
  // int n; cin >> n;
  // vi v = inp(n);
  // sort(all(v));
  // dbg(v);
  // int i = n - 1;
  // while (i > 0 && v[i - 1] + v[i] > v[n - 1]) i--;
  // int j = 2;
  // while (j < n && v[0] + v[1] > v[j]) j++;
  // cout << min(i, n - j) << endl;
  //find all correct sequences
  // int l = 0;
  // for (int i = 0; i < n - 1; i++) {
  //   int p = lower_bound(all(v), v[i] + v[i + 1]) - v.begin();
  //   dbg(p-i);
  //   smax(l, p - i);//track max correct seq len
  // }
  // cout << n - l << endl;//min changes req
  // string s; cin >> s;
  // unordered_set<int> st;
  // for (int i = 0; i + 3 < s.size(); i++) {
  //   if (s[i] == '1' && s[i + 1] == '1' && s[i + 2] == '0' && s[i + 3] == '0') {
  //     st.insert(i);
  //   }
  // }
  // dbg(st);
  // int n; cin >> n;
  // while (n--) {
  //   int pos, val; cin >> pos >> val;
  //   pos--;
  //   if (s[pos] != '0' + val) {
  //     if (val == 1) {
  //       if (st.find(pos - 2) != st.end()) st.erase(pos - 2);
  //       else if (st.find(pos - 3) != st.end()) st.erase(pos - 3);
  //       if (pos - 1 >= 0 && pos + 2 < s.size() && s[pos - 1] == '1' && s[pos + 1] == '0' && s[pos + 2] == '0') st.insert(pos - 1);
  //       else if (pos + 3 < s.size() && s[pos + 1] == '1' && s[pos + 2] == '0' && s[pos + 3] == '0') st.insert(pos);
  //     } else {
  //       if (st.find(pos) != st.end()) st.erase(pos);
  //       else if (st.find(pos - 1) != st.end()) st.erase(pos - 1);
  //       if (pos - 2 >= 0 && pos + 1 < s.size() && s[pos - 2] == '1' && s[pos - 1] == '1' && s[pos + 1] == '0') st.insert(pos - 2);
  //       else if (pos - 3 >= 0 && s[pos - 3] == '1' && s[pos - 2] == '1' && s[pos - 1] == '0') st.insert(pos - 3);
  //     }
  //     s[pos] = '0' + val;
  //   }
  //   dbg(s); dbg(st);
  //   cout << (st.size() > 0 ? "YES" : "NO") << endl;
  // }
  int n, m; cin >> n >> m;
  vs v(n);//fix this
  for (int i = 0; i < n; i++) cin >> v[i];
  int res = 0;
  for (int k = 0; k < min(n, m) / 2; k++) {
    string s = "";
    int i = k, j = k;
    while (j < m - k) {
      s += v[i][j];
      j++;
    }
    j--;
    i++;
    while (i < n - k) {
      s += v[i][j];
      i++;
    }
    i--;
    j--;
    while (j >= k) {
      s += v[i][j];
      j--;
    }
    j++;
    i--;
    while (i > k) {
      s += v[i][j];
      i--;
    }
    s += s[0]; s += s[1]; s += s[2];
    dbg(s);
    for (int i = 0; i + 3 < s.size(); i++) res += s.substr(i, 4) == "1543";
  }
  cout << res << endl;
}

/********************************************************/
#undef int
int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
#ifndef ONLINE_JUDGE
  freopen("err.txt", "w", stderr);
#endif
  big_line();
  int t = 1;
  cin >> t;
  while (t--) {
    solve();
    big_line();
  }
  return 0;
}