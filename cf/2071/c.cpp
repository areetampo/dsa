#include <bits/stdc++.h>
using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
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

inline void precomputation() {

}
bool path(const vector<vector<int>>& adj, int curr, int end, vector<int>& vis, vector<int>& start_to_end) {
  start_to_end.push_back(curr);
  vis[curr] = 1;
  if (curr == end) return true;
  for (int nb : adj[curr]) {
    if (vis[nb] == 0) {
      if (path(adj, nb, end, vis, start_to_end)) return true;
    }
  }
  vis[curr] = 0;
  start_to_end.pop_back();
  return false;
}
void dfs(const vector<vector<int>>& adj, vector<int>& vis, int curr, vector<int>& res) {
  vis[curr] = 1;
  for (int nb : adj[curr]) {
    if (vis[nb] == 0) {
      dfs(adj, vis, nb, res);
    }
  }
  res.push_back(curr);
}
vector<int> satisfy(const vector<vector<int>>& adj, int start, int nb1, int nb2 = -1) {
  vector<int> res;
  // vector<vector<int>> paths;
  vector<int> vis(adj.size(), 0);
  vis[start] = 1;
  if (nb1 != -1) vis[nb1] = 1;
  if (nb2 != -1) vis[nb2] = 1;
  for (int nb : adj[start]) {
    if (vis[nb] == 0) {
      // paths.push_back(vector<int>());
      dfs(adj, vis, nb, res);
    }
  }
  // sort(paths.begin(), paths.end(), [] (const vector<int>& a, const vector<int>& b) {
  //   return a.size() < b.size();
  //   });
  // dbg(paths);
  // if (paths.empty()) return res;
  // int i = 0, j = paths.size() - 1;
  // while (i < j) {
  //   if (paths[i].size() <= paths[j].size()) {
  //     while (!paths[i].empty()) {
  //       res.push_back(paths[i].back());
  //       res.push_back(paths[j].back());
  //       paths[i].pop_back();
  //       paths[j].pop_back();
  //     }
  //     i++;
  //   } else {
  //     while (!paths[j].empty()) {
  //       res.push_back(paths[i].back());
  //       res.push_back(paths[j].back());
  //       paths[i].pop_back();
  //       paths[j].pop_back();
  //     }
  //     j--;
  //   }
  // }
  // while (!paths[i].empty()) res.push_back(paths[i].back()), paths[i].pop_back();
  return res;
}
inline void solve() {
  int n, start, end; cin >> n >> start >> end;
  start--; end--;
  vector<vector<int>> adj(n);
  for (int i = 0; i < n - 1; i++) {
    int u, v; cin >> u >> v;
    u--; v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  // if (n == 1) { cout << "1\n"; return; }
  vector<int> vis(n, 0);
  vector<int> start_to_end;
  path(adj, start, end, vis, start_to_end);
  int path_size = start_to_end.size();
  // dbg(start_to_end);
  // dbg(vis);
  // vector<int> res = satisfy(adj, start, path_size >= 2 ? start_to_end[1] : -1);
  vector<int> res;
  dfs(adj, vis, start, res);
  // res.pb(start);
  // dbg(res); small_line();
  for (int i = 1; i < start_to_end.size() - 1; i++) {
    // vector<int> r = satisfy(adj, start_to_end[i], start_to_end[i - 1], start_to_end[i + 1]);
    // res.insert(res.end(), r.begin(), r.end());
    dfs(adj, vis, start_to_end[i], res);
    // res.pb(start_to_end[i]);
    // dbg(res); small_line();
  }
  if (start != end) {
    // vector<int> r = satisfy(adj, end, end, path_size >= 2 ? start_to_end[start_to_end.size() - 2] : -1);
    // res.insert(res.end(), r.begin(), r.end());
    dfs(adj, vis, end, res);
    // res.pb(end);
  }
  // dbg(res.size()); dbg(res);
  for (int& i : res) cout << i + 1 << " ";
  cout << "\n";
}

/********************************************************/
i32 main() {
  ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#ifndef ONLINE_JUDGE
  freopen("err.txt", "w", stderr);
#endif
  auto time_begin = std::chrono::high_resolution_clock::now();
  big_line();
  precomputation();
  i32 t = 1;
  cin >> t;
  while (t--) {
    solve();
    big_line();
  }
  auto time_end = std::chrono::high_resolution_clock::now();
  cerr << "Time: " << std::chrono::duration_cast<std::chrono::nanoseconds>(time_end - time_begin).count() * 1e-9 << "s\n";
  return 0;
}