#define DEBUG_MODE 1

// LC_LOCAL is set on your Windows PC (or with -DLOCAL), never on LeetCode's Linux judge
#if defined(_WIN32) || defined(LOCAL) || defined(__INTELLISENSE__)
#define LC_LOCAL 1
#else
#define LC_LOCAL 0
#endif
#if !DEBUG_MODE
#define NDEBUG
#endif

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

/********************************************************/
/* Types & Aliases                                      */
/********************************************************/
using u8 = uint8_t;   using u16 = uint16_t;  using u32 = uint32_t;  using u64 = uint64_t;
using i8 = int8_t;    using i16 = int16_t;   using i32 = int32_t;   using i64 = int64_t;
using ll = long long;
#ifdef __SIZEOF_INT128__
using u128 = __uint128_t;
using i128 = __int128_t;
#else
using u128 = u64;
using i128 = i64;
#endif
using f32 = float;  using f64 = double;  using f80 = long double;

using vint = vector<int>; using vvint = vector<vint>;
using vi = vector<i64>;  using vvi = vector<vi>;
using vl = vector<ll>;   using vvl = vector<vl>;
using vb = vector<bool>; using vvb = vector<vb>;
using vc = vector<char>; using vvc = vector<vc>;
using vs = vector<string>; using vvs = vector<vs>;
using pii = pair<i64, i64>; using vpi = vector<pii>; using vvpi = vector<vpi>;
using pll = pair<ll, ll>;   using vpl = vector<pll>; using vvpl = vector<vpl>;
using tii = tuple<i64, i64, i64>; using vti = vector<tii>;

struct chash {
  static u64 sm(u64 x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
  size_t operator()(u64 x) const {
    static const u64 R = chrono::steady_clock::now().time_since_epoch().count();
    return sm(x + R);
  }
  template <class T, enable_if_t<is_floating_point_v<T>, int> = 0> size_t operator()(T x) const {
    if (x == 0) x = 0;
    double d = (double)x;
    u64 b; memcpy(&b, &d, sizeof b);
    return (*this)(b);
  }
  template <class A, class B> size_t operator()(const pair<A, B>& p) const {
    return sm((*this)(p.first) * 31 + (*this)(p.second));
  }
  size_t operator()(const string& s) const {
    static const u64 R = chrono::steady_clock::now().time_since_epoch().count();
    u64 h = R;
    for (unsigned char c : s) h = sm(h + c);
    return h;
  }
  template <class... A> size_t operator()(const tuple<A...>& t) const {
    u64 h = 0;
    apply([&] (const auto&... e) { ((h = sm(h * 31 + (*this)(e))), ...); }, t);
    return h;
  }
  template <class T> size_t operator()(const vector<T>& v) const {
    u64 h = v.size();
    for (const auto& e : v) h = sm(h * 31 + (*this)(e));
    return h;
  }
  template <class T, size_t N> size_t operator()(const array<T, N>& v) const {
    u64 h = N;
    for (const auto& e : v) h = sm(h * 31 + (*this)(e));
    return h;
  }
};
template <class K, class V> using UMap = unordered_map<K, V, chash>;
template <class K> using USet = unordered_set<K, chash>;
template <class K, class V> using Map = map<K, V>;
template <class K> using Set = set<K>;
template <class K> using MSet = multiset<K>;
template <class T> using PQ = priority_queue<T>;
template <class T> using PQG = priority_queue<T, vector<T>, greater<T>>;
// order statistics set. OST<i64> s; s.insert(x); s.find_by_order(k) -> iterator to k-th smallest (0-indexed)
// s.order_of_key(x) -> count of elements < x. No duplicates: insert pair{x, unique_id} for multiset behaviour
template <class T> using OST = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

/********************************************************/
/* Constants & Small Utilities                          */
/********************************************************/
constexpr int dir[5] = { 1, 0, -1, 0, 1 };
constexpr int dir8[9] = { 1, 1, 0, -1, -1, 1, -1, 0, 1 };
constexpr i32 imax = numeric_limits<i32>::max();
constexpr i32 imin = numeric_limits<i32>::min();
constexpr i64 lmax = numeric_limits<i64>::max();
constexpr i64 lmin = numeric_limits<i64>::min();
constexpr f64 dmax = numeric_limits<f64>::max();
constexpr f64 dmin = numeric_limits<f64>::lowest();
constexpr i64 INF = 2'000'000'000'000'000'000LL;
constexpr f64 DINF = numeric_limits<f64>::infinity();
constexpr i64 MOD1 = 1'000'000'007;
constexpr i64 MOD2 = 998'244'353;
constexpr i64 MOD = MOD1;

template <class T> inline bool smin(T& a, const T& b) { return b < a ? (a = b, true) : false; }
template <class T> inline bool smax(T& a, const T& b) { return a < b ? (a = b, true) : false; }
template <class T> inline i32 sz(const T& c) { return (i32)c.size(); }
template <class T> inline T sign(T x) { return (x > 0) - (x < 0); }
template <class A, class B, class C> inline bool inside(A x, B lo, C hi) { return lo <= x && x <= hi; }
template <class C> inline i64 argmin(const C& c) { return min_element(c.begin(), c.end()) - c.begin(); }
template <class C> inline i64 argmax(const C& c) { return max_element(c.begin(), c.end()) - c.begin(); }

inline i64 popcount(u64 x) { return __builtin_popcountll(x); }
inline i64 ctz(u64 x) { return x ? __builtin_ctzll(x) : 64; }
inline i64 clz(u64 x) { return x ? __builtin_clzll(x) : 64; }
inline i64 lg(u64 x) { return x ? 63 - __builtin_clzll(x) : -1; }
inline bool bit(u64 x, int i) { return (x >> i) & 1; }

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
inline i64 rnd(i64 lo, i64 hi) { return uniform_int_distribution<i64>(lo, hi)(rng); }

inline void yn(bool b) { cout << (b ? "Yes" : "No") << '\n'; }
inline void YN(bool b) { cout << (b ? "YES" : "NO") << '\n'; }

template <class T> void print_fp(T x, int precision = 15) {
  cout << fixed << setprecision(precision) << x << '\n';
}

/********************************************************/
/* Macros                                               */
/********************************************************/
#define fo(i, x, y, ...) for (i64 i = (x); i < (y); i += (1 __VA_OPT__(* 0 + (__VA_ARGS__))))
#define fr(i, x, y, ...) for (i64 i = (x); i >= (y); i -= (1 __VA_OPT__(* 0 + (__VA_ARGS__))))
#define fox(i, x, y, expr) for (i64 i = (x); i < (y); i = (expr))
#define frx(i, x, y, expr) for (i64 i = (x); i >= (y); i = (expr))
#define REP_(n, id) for (i64 _r##id = 0; _r##id < (n); ++_r##id)
#define REP(n, id) REP_(n, id)
#define rep(n) REP(n, __COUNTER__)
#define trav(a, b) for (auto& a : b)
#define CA const auto&
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define all(x) (x).begin(), (x).end()
#define allr(x) (x).rbegin(), (x).rend()

/********************************************************/
/* Debug (compiled out if DEBUG_MODE is 0)      */
/********************************************************/
// debug stream: cerr locally (everything goes to dbg/1.txt), cout on LeetCode so it shows in the Stdout box
#if LC_LOCAL
#define DOUT cerr
#else
#define DOUT cout
#endif
// dbg(a, b) prints "a = .., b = .." for pretty much anything: containers, pairs, tuples, nested stuff, enums, optional
// a pointer prints what it points to (&5, null for nullptr) but only one level deep: any pointer inside that is just "ptr"
// so a list/tree node prints as {val = 5, left = ptr, right = null} instead of dumping everything behind it
// dbgf(x) is the "full" version: for a list node pointer it prints 1 -> 2 -> 3 -> null, for a tree node pointer the level order [1, 2, 3, null, 4]
// (also works on a vector / map of such pointers). cycles are cut instead of looping
// plain structs print their fields as {1, 2, 3}. if a struct has members that are arrays, or has a constructor, put DBG_FIELDS(x, y) inside it to get {x = 1, y = 2}
// stack, queue, deque, pq all print left to right starting from the end you take from (top / front)
// assert_eq(x, y) aborts and shows both values when they differ, for checking against a brute force
// sl / bl print a short / long dashed line
#if DEBUG_MODE || LC_LOCAL
#define DBG_FIELDS(...) auto _dbg_fields() const { return make_pair(string(#__VA_ARGS__), tie(__VA_ARGS__)); }
template <class T> struct is_pair : false_type {};
template <class A, class B> struct is_pair<pair<A, B>> : true_type {};
template <class T> struct is_tuple : false_type {};
template <class... A> struct is_tuple<tuple<A...>> : true_type {};
template <class T> struct is_adapter : false_type {};
template <class T, class C> struct is_adapter<stack<T, C>> : true_type {};
template <class T, class C> struct is_adapter<queue<T, C>> : true_type {};
template <class T, class C, class P> struct is_adapter<priority_queue<T, C, P>> : true_type {};
template <class T> struct is_smart : false_type {};
template <class T> struct is_smart<shared_ptr<T>> : true_type {};
template <class T, class D> struct is_smart<unique_ptr<T, D>> : true_type {};
template <class T> struct is_opt : false_type {};
template <class T> struct is_opt<optional<T>> : true_type {};
template <class T, class = void> struct is_iter : false_type {};
template <class T> struct is_iter<T, void_t<decltype(begin(declval<T&>())), decltype(end(declval<T&>()))>> : true_type {};
template <class T, class = void> struct is_streamable : false_type {};
template <class T> struct is_streamable<T, void_t<decltype(declval<ostream&>() << declval<const T&>())>> : true_type {};
// anything with val + next counts as a list node, val + left + right as a tree node
template <class T, class = void> struct has_next : false_type {};
template <class T> struct has_next<T, void_t<decltype(declval<T&>().val), decltype(declval<T&>().next)>> : true_type {};
template <class T, class = void> struct has_lr : false_type {};
template <class T> struct has_lr<T, void_t<decltype(declval<T&>().val), decltype(declval<T&>().left), decltype(declval<T&>().right)>> : true_type {};
template <class T, class = void> struct has_fields : false_type {};
template <class T> struct has_fields<T, void_t<decltype(declval<const T&>()._dbg_fields())>> : true_type {};

// counts the members of a plain struct by checking how many initialisers it accepts (up to 10)
struct _any { template <class U> constexpr operator U() const; };
template <class T, size_t... I> auto _brace(index_sequence<I...>) -> decltype(T{ (void(I), _any{})... }, true_type{});
template <class T, size_t N, class = void> struct _brace_ok : false_type {};
template <class T, size_t N> struct _brace_ok < T, N, void_t<decltype(_brace<T>(make_index_sequence<N>{})) >> : true_type {};
template <class T, size_t N = 1> constexpr size_t _nf() {
  if constexpr (N > 11 || !_brace_ok<T, N>::value) return N - 1; else return _nf<T, N + 1>();
}
template <class T> auto _as_tuple(const T& x) {
  constexpr size_t N = _nf<T>();
  if constexpr (N == 1) { const auto& [a] = x; return tie(a); } else if constexpr (N == 2) { const auto& [a, b] = x; return tie(a, b); } else if constexpr (N == 3) { const auto& [a, b, c] = x; return tie(a, b, c); } else if constexpr (N == 4) { const auto& [a, b, c, d] = x; return tie(a, b, c, d); } else if constexpr (N == 5) { const auto& [a, b, c, d, e] = x; return tie(a, b, c, d, e); } else if constexpr (N == 6) { const auto& [a, b, c, d, e, f] = x; return tie(a, b, c, d, e, f); } else if constexpr (N == 7) { const auto& [a, b, c, d, e, f, g] = x; return tie(a, b, c, d, e, f, g); } else if constexpr (N == 8) { const auto& [a, b, c, d, e, f, g, h] = x; return tie(a, b, c, d, e, f, g, h); } else if constexpr (N == 9) { const auto& [a, b, c, d, e, f, g, h, i] = x; return tie(a, b, c, d, e, f, g, h, i); } else { const auto& [a, b, c, d, e, f, g, h, i, j] = x; return tie(a, b, c, d, e, f, g, h, i, j); }
}

template <class T, class C> T _top(const stack<T, C>& s) { return s.top(); }
template <class T, class C> T _top(const queue<T, C>& s) { return s.front(); }
template <class T, class C, class P> T _top(const priority_queue<T, C, P>& s) { return s.top(); }

template <class T> void _print(const T& x);
inline vector<string> _dbg_split(const string& s);
inline int& _pd() { static int d = 0; return d; }   // > 0 while we're inside a struct / pointee, pointers met there print as "ptr"
struct _Dg { _Dg() { _pd()++; } ~_Dg() { _pd()--; } };

template <class N> void _print_list(const N* p) {
  unordered_map<const N*, int> seen; int idx = 0;
  while (p) {
    if (seen.count(p)) { DOUT << "(back to #" << seen[p] << ")"; return; }
    seen[p] = idx++;
    _print(p->val); DOUT << " -> ";
    p = p->next;
  }
  DOUT << "null";
}
template <class N> void _print_tree(const N* root) {
  if (!root) { DOUT << "null"; return; }
  vector<const N*> v{ root }; unordered_set<const N*> seen{ root };
  for (size_t i = 0; i < v.size(); i++) if (v[i]) {
    for (const N* c : { (const N*)v[i]->left, (const N*)v[i]->right }) {
      if (c && seen.count(c)) c = nullptr;   // shared / looped child, don't follow it again
      if (c) seen.insert(c);
      v.push_back(c);
    }
  }
  while (!v.empty() && !v.back()) v.pop_back();
  DOUT << "[";
  for (size_t i = 0; i < v.size(); i++) { if (i) DOUT << ", "; if (v[i]) _print(v[i]->val); else DOUT << "null"; }
  DOUT << "]";
}

template <class N> void _print_node(const N& n) {
  _Dg g;
  DOUT << "{val = "; _print(n.val);
  if constexpr (has_next<N>::value) { DOUT << ", next = "; _print(n.next); } else { DOUT << ", left = "; _print(n.left); DOUT << ", right = "; _print(n.right); }
  DOUT << "}";
}

template <class T> void _print(const T& x) {
  if constexpr (is_same_v<T, string> || is_same_v<T, string_view>) DOUT << '"' << x << '"';
  else if constexpr (is_same_v<T, char>) DOUT << '\'' << x << '\'';
  else if constexpr (is_same_v<T, bool>) DOUT << (x ? "true" : "false");
  else if constexpr (is_enum_v<T>) DOUT << (i64)static_cast<underlying_type_t<T>>(x);
#ifdef __SIZEOF_INT128__
  else if constexpr (is_same_v<T, i128> || is_same_v<T, u128>) {   // cerr can't print these directly
    if (x == 0) { DOUT << 0; return; }
    string s; T y = x; bool neg = false;
    if constexpr (is_same_v<T, i128>) if (y < 0) { neg = true; y = -y; }
    while (y > 0) { s += char('0' + (int)(y % 10)); y /= 10; }
    if (neg) s += '-';
    reverse(s.begin(), s.end()); DOUT << s;
  }
#endif
  else if constexpr (is_pair<T>::value) {
    DOUT << "{"; _print(x.first); DOUT << ", "; _print(x.second); DOUT << "}";
  } else if constexpr (is_tuple<T>::value) {
    DOUT << "{";
    apply([] (const auto&... e) { size_t i = 0; ((DOUT << (i++ ? ", " : ""), _print(e)), ...); }, x);
    DOUT << "}";
  } else if constexpr (is_smart<T>::value) {
    _print(x.get());
  } else if constexpr (is_opt<T>::value) {
    if (x) _print(*x); else DOUT << "null";
  } else if constexpr (is_pointer_v<T>) {
    using E = remove_cv_t<remove_pointer_t<T>>;
    if (!x) DOUT << "null";
    else if constexpr (is_same_v<E, char>) DOUT << '"' << x << '"';
    else if constexpr (is_void_v<E>) DOUT << "ptr";
    else if constexpr (is_function_v<E>) DOUT << "<fn>";
    else if (_pd() > 0) DOUT << "ptr";
    else {
      _Dg g;
      if constexpr (!(has_next<E>::value || has_lr<E>::value)) DOUT << "&";   // nodes print bare, everything else gets a leading &
      _print(*x);
    }
  } else if constexpr (has_fields<T>::value) {
    _Dg g;
    auto nt = x._dbg_fields();
    auto names = _dbg_split(nt.first); size_t i = 0;
    DOUT << "{";
    apply([&] (const auto&... e) { ((DOUT << (i ? ", " : "") << names[i] << " = ", _print(e), ++i), ...); }, nt.second);
    DOUT << "}";
  } else if constexpr (has_next<T>::value || has_lr<T>::value) {
    _print_node(x);
  } else if constexpr (is_adapter<T>::value) {
    T c = x; vector<decay_t<decltype(_top(c))>> v;   // work on a copy and pop it dry
    while (!c.empty()) { v.push_back(_top(c)); c.pop(); }
    _print(v);
  } else if constexpr (is_iter<T>::value) {
    DOUT << "["; bool first = true;
    for (const auto& e : x) { if (!first) DOUT << ", "; first = false; _print(e); }
    DOUT << "]";
  } else if constexpr (is_streamable<T>::value) {
    DOUT << x;
  } else if constexpr (is_aggregate_v<T> && _nf<T>() >= 1 && _nf<T>() <= 10) {
    _Dg g;
    auto t = _as_tuple(x);
    DOUT << "{";
    apply([] (const auto&... e) { size_t i = 0; ((DOUT << (i++ ? ", " : ""), _print(e)), ...); }, t);
    DOUT << "}";
  } else DOUT << "<?>";
}

// full structure for list / tree node pointers (or a vector / map / pair of them), anything else prints as usual
template <class T> void _whole(const T& x) {
  if constexpr (is_pointer_v<T>) {
    using E = remove_cv_t<remove_pointer_t<T>>;
    if constexpr (has_next<E>::value) _print_list(x);
    else if constexpr (has_lr<E>::value) _print_tree(x);
    else _print(x);
  } else if constexpr (is_smart<T>::value) {
    _whole(x.get());
  } else if constexpr (is_pair<T>::value) {
    DOUT << "{"; _whole(x.first); DOUT << ", "; _whole(x.second); DOUT << "}";
  } else if constexpr (is_iter<T>::value && !is_same_v<T, string> && !is_same_v<T, string_view>) {
    DOUT << "["; bool first = true;
    for (const auto& e : x) { if (!first) DOUT << ", "; first = false; _whole(e); }
    DOUT << "]";
  } else _print(x);
}

// splits "a, f(x, y), v" on top level commas only, so the names line up with the values
inline vector<string> _dbg_split(const string& s) {
  vector<string> res; string cur; int depth = 0;
  for (char c : s) {
    if (c == '(' || c == '[' || c == '{') depth++;
    if (c == ')' || c == ']' || c == '}') depth--;
    if (c == ',' && depth == 0) { res.push_back(cur); cur.clear(); } else cur += c;
  }
  res.push_back(cur);
  for (auto& t : res) {
    size_t a = t.find_first_not_of(" \t"), b = t.find_last_not_of(" \t");
    t = (a == string::npos) ? "" : t.substr(a, b - a + 1);
  }
  return res;
}
template <class... A> void _dbg_impl(const vector<string>& names, const A&... a) {
  size_t i = 0;
  ((DOUT << names[i++] << " = ", _print(a), DOUT << (i < sizeof...(A) ? ", " : "\n")), ...);
}
template <class... A> void _dbgf_impl(const vector<string>& names, const A&... a) {
  size_t i = 0;
  ((DOUT << names[i++] << " = ", _whole(a), DOUT << (i < sizeof...(A) ? ", " : "\n")), ...);
}
#else
#define DBG_FIELDS(...)
#endif

#if DEBUG_MODE
#define dbg(...) do { auto _n = _dbg_split(#__VA_ARGS__); _dbg_impl(_n, __VA_ARGS__); } while (0)
#define dbgf(...) do { auto _n = _dbg_split(#__VA_ARGS__); _dbgf_impl(_n, __VA_ARGS__); } while (0)
#define assert_eq(a, b) do { auto _x = (a); auto _y = (b); if (!(_x == _y)) { \
    DOUT << "mismatch: "; _print(_x); DOUT << " vs "; _print(_y); DOUT << endl; abort(); } } while (0)
inline void dsep(int n = 40) { DOUT << string(n, '-') << "\n"; }
#define sl dsep(20)
#define bl dsep(40)
#else
#define dbg(...) ((void)0)
#define dbgf(...) ((void)0)
#define assert_eq(a, b) ((void)0)
inline void dsep(int = 40) {}
#define sl
#define bl
#endif

/********************************************************/
/* ListNode / TreeNode                                  */
/********************************************************/
#if LC_LOCAL
struct ListNode {
  int val;
  ListNode* next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode* next) : val(x), next(next) {}
};

struct TreeNode {
  int val;
  TreeNode* left;
  TreeNode* right;
  TreeNode() : val(0), left(nullptr), right(nullptr) {}
  TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
  TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};
#endif

/********************************************************/
/* List / Tree Helpers                                  */
/********************************************************/
// Templated on Node so they work with LeetCode's own ListNode/TreeNode too. Call with the type: buildList<ListNode>({1, 2, 3})
template <class Node> Node* buildList(const vi& v) {
  Node dummy(0);
  Node* cur = &dummy;
  trav(x, v) {
    cur->next = new Node(x);
    cur = cur->next;
  }
  return dummy.next;
}

template <class Node> void freeList(Node* head) {
  while (head) {
    Node* nxt = head->next;
    delete head;
    head = nxt;
  }
}

// INT_MIN marks a missing child (change with the second argument) | freeTree(root) -> delete the tree
template <class Node>
Node* buildTree(const vector<int>& v, int sentinel = INT_MIN) {
  if (v.empty() || v[0] == sentinel) return nullptr;
  Node* root = new Node(v[0]);
  queue<Node*> q;
  q.push(root);
  size_t i = 1;
  while (i < v.size() && !q.empty()) {
    Node* cur = q.front();
    q.pop();
    if (i < v.size()) {
      if (v[i] != sentinel) {
        cur->left = new Node(v[i]);
        q.push(cur->left);
      }
      i++;
    }
    if (i < v.size()) {
      if (v[i] != sentinel) {
        cur->right = new Node(v[i]);
        q.push(cur->right);
      }
      i++;
    }
  }
  return root;
}

template <class Node> void freeTree(Node* root) {
  if (!root) return;
  freeTree(root->left);
  freeTree(root->right);
  delete root;
}

/********************************************************/
/* Local tests (LeetCode never compiles this part)      */
/********************************************************/
#if LC_LOCAL
constexpr int null = INT_MIN; // for trees: buildTree<TreeNode>({1, null, 2})

template <class T> string _str(const T& x) {
  ostringstream os;
  auto* old = DOUT.rdbuf(os.rdbuf());
  _whole(x);
  DOUT.rdbuf(old);
  return os.str();
}
template <class T> void show(const T& got) { cout << _str(got) << '\n'; }
// check(got, expected): works for numbers, strings, vectors, linked lists and trees
int _test_id = 0;
template <class T> void check(const T& got, const type_identity_t<T>& want) {
  int id = ++_test_id;
  bool ok;
  if constexpr (is_floating_point_v<T>) ok = fabs(got - want) <= 1e-5 * max<T>(1, fabs(want));
  else ok = _str(got) == _str(want);
  cout << "Test " << id << (ok ? ": PASS" : ": FAIL") << "  got " << _str(got);
  if (!ok) cout << "  expected " << _str(want);
  cout << '\n';
}

class Solution; // defined at the bottom of the file

// runs before anything in the Solution section, so its dbg() output and time are logged too
chrono::steady_clock::time_point _t0;
const bool _local_setup = [] () {
  ios_base::sync_with_stdio(false); // must come before redirecting, or it undoes the redirect
  cin.tie(nullptr);
  cout << unitbuf; // keeps output visible even if the program crashes
  filesystem::create_directories("dbg");
  static auto* log_file = new ofstream("dbg/1.txt"); // never deleted: cerr uses it until exit
  cerr.rdbuf(log_file->rdbuf());
  cout.rdbuf(log_file->rdbuf());
  _t0 = chrono::steady_clock::now();
  return true;
}();

// a template, so it can use Solution before the class is defined
template <class S = Solution> void run_tests() {
  S sol;

  // write your tests here, one { } block each
  {

  }
}

int main() {
  run_tests();
#if DEBUG_MODE
  auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - _t0).count();
  cerr << "time: " << ms << " ms\n";
#endif
}
#endif

/********************************************************/
/* Solution: globals, precomputation, then class Solution */
/********************************************************/

/*
 * LeetCode 3501: Maximize Active Section with Trade II
 *
 * IDEA
 *   A trade removes a block of 1s enclosed by 0s, then fills a block of
 *   0s with 1s. The net gain is the total length of two adjacent 0-blocks.
 *
 *       answer = (1s in whole string) + (best adjacent 0-block pair in [L, R])
 *
 * STORAGE
 *   rs = [-1, s0, e0, s1, e1, ..., n]
 *   Block k is [rs[2k+1], rs[2k+2]]. -1 and n are sentinels.
 *
 * QUERY
 *   i = first block ending at or after L
 *   j = last block starting at or before R
 *   - j <= i: fewer than two blocks, so the gain is 0.
 *   - Pairs (i, i+1) and (j-1, j) may be cut by L or R, so clip them.
 *   - Pairs starting at i+1 ... j-2 are fully inside: use the sparse table.
 *
 * COMPLEXITY (m = number of 0-blocks, q = number of queries)
 *   Build:   O(n + m log m)
 *   Queries: O(q log m), from the binary searches. Range max is O(1).
 *   Space:   O(n + m log m)
 */

vi _lg; // _lg[x] = floor(log2(x))

const bool _init = [] () {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  _lg.assign(1e5 + 1, 0);
  fo(i, 2, sz(_lg)) {
    _lg[i] = _lg[i / 2] + 1;
  }

  return true;
}();

class Solution {
  public:
  vector<int> maxActiveSectionsAfterTrade(string s, vector<vector<int>>& queries) {
    int n = sz(s);

    // count 1s and record the start and end of every 0-block
    int ones = 0;
    vint rs = { -1 };
    fo(i, 0, n) {
      if (s[i] == '1') ones++;
      else if (i == 0 || s[i - 1] == '1') rs.pb(i), rs.pb(i); // new block
      else rs.back() = i;                                    // extend block
    }
    rs.pb(n);

    // sp[0][i] = length of zero-block i.
    // sp[1][i] = sum of lengths of blocks i and i+1 (one pair).
    //
    // sp[j][i] = maximum pair sum over 2^(j-1) consecutive pairs,
    //            starting at pair index i, for j >= 1.
    //
    // Thus, sp[j] corresponds to normal sparse table level j-1.
    int m = (sz(rs) - 2) / 2, LOG = 2;
    while ((1ll << (LOG - 1)) <= m - 1) LOG++;
    vvint sp(LOG, vint(m));
    fo(i, 0, m) sp[0][i] = rs[i * 2 + 2] - rs[i * 2 + 1] + 1;
    // Level 1: each entry represents exactly 1 pair.
    fo(i, 0, m - 1) sp[1][i] = sp[0][i] + sp[0][i + 1];
    // Level j: combine two ranges of 2^(j-2) pairs.
    // The second range starts w pairs after the first.
    fo(j, 2, LOG) {
      i64 w = 1ll << (j - 2);
      for (int i = 0; i + 2 * w <= m - 1; i++) {
        sp[j][i] = max(sp[j - 1][i], sp[j - 1][i + w]);
      }
    }

    // Maximum pair sum over pair indices [l, r], inclusive.
    auto query = [&] (int l, int r) -> int {
      int k = _lg[r - l + 1];
      // k is the normal sparse table level (interval length 2^k).
      // Our corresponding level is k+1 because sp[0] is an extra level.
      return max(sp[k + 1][l], sp[k + 1][r - (1 << k) + 1]);
    };

    vint res;
    trav(Q, queries) {
      int L = Q[0], R = Q[1], zeros = 0;

      // positions in rs
      int p = lower_bound(all(rs), L) - rs.begin();     // first >= L
      int q = upper_bound(all(rs), R) - rs.begin() - 1; // last <= R

      // p even: rs[p] is an end, so a block is cut by L
      // q odd: rs[q] is a start, so a block is cut by R
      bool cut_left = !(p & 1), cut_right = q & 1;

      // first and last FULL blocks inside [L, R]
      int B1 = (cut_left ? p + 1 : p) / 2;
      int B2 = (cut_right ? q - 2 : q - 1) / 2; // -1 if there is none

      // lengths of the cut parts (used only if the flag is true)
      int left_len = cut_left ? rs[p] - L + 1 : 0;
      int right_len = cut_right ? R - rs[q] + 1 : 0;

      // cut block + neighbouring full block
      if (B1 <= B2) {
        if (cut_left) smax(zeros, left_len + sp[0][B1]);
        if (cut_right) smax(zeros, sp[0][B2] + right_len);
      }

      // two cut blocks next to each other, no full block
      if (cut_left && cut_right && B1 == B2 + 1) {
        smax(zeros, left_len + right_len);
      }

      // pairs of full blocks
      if (B1 < B2) smax(zeros, query(B1, B2 - 1));

      res.pb(ones + zeros);
    }

    return res;
  }
};
