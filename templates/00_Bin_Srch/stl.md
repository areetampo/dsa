# C++ STL Binary Search Revision Guide (`lower_bound` & `upper_bound`)

## 1. Core Definitions (Default Ascending Order)

Both functions search a **sorted** half-open range `[first, last)` in $O(\log N)$ time:

- **`std::lower_bound(first, last, val)`**
  - Finds the **first** element `elem` such that `elem >= val` (i.e., `!(elem < val)`).
  - In other words, the first valid position where `val` can be inserted without breaking sorted order.

- **`std::upper_bound(first, last, val)`**
  - Finds the **first** element `elem` such that `elem > val` (i.e., `val < elem`).
  - In other words, one past the last occurrence of `val`.

---

## 2. Custom Comparator Rules (`comp`)

C++ binary search requires `comp(a, b)` to model a **strict weak ordering** (`<`, never `<=` or `>=`):

1. **`std::lower_bound(first, last, val, comp)`**
   - **Parameter order:** `comp(const Elem& elem, const Val& val)`
   - **Meaning:** Returns `true` while `elem` comes **strictly before** `val`.
   - **Result:** First iterator where `comp(elem, val)` is **`false`**.

2. **`std::upper_bound(first, last, val, comp)`**
   - **Parameter order:** `comp(const Val& val, const Elem& elem)`
   - **Meaning:** Returns `true` once `val` comes **strictly before** `elem`.
   - **Result:** First iterator where `comp(val, elem)` is **`true`**.

> **Mental Rule:** Partition the range into `[all true ... | all false ...]` for `lower_bound` (returns first `false`), and `[all false ... | all true ...]` for `upper_bound` (returns first `true`).

---

## 3. Code Examples

### A. Standard Ascending Vector

```cpp
#include <algorithm>
#include <vector>
using namespace std;

vector<int> v = {10, 20, 20, 20, 30, 40};

// First element >= 20 -> index 1
auto lb = lower_bound(v.begin(), v.end(), 20);

// First element > 20  -> index 4 (value 30)
auto ub = upper_bound(v.begin(), v.end(), 20);

// Count of 20s in v -> 4 - 1 = 3
int count_20 = ub - lb;
```

### B. Custom Comparator (Structs, Pairs, or Indirect Lookup)

Suppose `arr` is sorted by a key (e.g., `item.key` or `lookup[idx]`) in **ascending** order:

```cpp
struct Item {
    int key;
    int value;
};

vector<Item> arr = {{10, 1}, {20, 2}, {20, 3}, {30, 4}};
int target = 20;

// First item with item.key >= target
auto lb = lower_bound(arr.begin(), arr.end(), target,
    [](const Item& elem, int val) {
        return elem.key < val; // true while still strictly before target
    });

// First item with item.key > target
auto ub = upper_bound(arr.begin(), arr.end(), target,
    [](int val, const Item& elem) {
        return val < elem.key; // true once strictly after target
    });
```

### C. Descending Array & Reverse Iterators (`rbegin()` / `rend()`)

If `desc` is sorted **descending** (`desc[0] > desc[1] > ...`), then `desc.rbegin()` to `desc.rend()` is **ascending**:

```cpp
vector<int> desc = {40, 30, 20, 20, 10};

// Search from smallest to largest via reverse iterators:
// First element > 20 in ascending reverse order -> points to 30
auto rit = upper_bound(desc.rbegin(), desc.rend(), 20,
    [](int val, int elem) {
        return val < elem;
    });

int ans = (rit == desc.rend()) ? -1 : *rit;
```

Alternatively, search a **descending** vector directly using `greater<>` or flipped `<`:

```cpp
// First element <= target in a descending vector:
auto lb_desc = lower_bound(desc.begin(), desc.end(), 20, greater<int>());

// First element < target in a descending vector:
auto ub_desc = upper_bound(desc.begin(), desc.end(), 20, greater<int>());
```

---

## 4. Common Pitfalls Checklist

- **Never use `<=` or `>=` inside `comp`:** Violates strict weak ordering (`comp(x, x)` must always be `false`). To search for `> target` with `lower_bound` on integers, search for `target + 1` with `<` instead.
- **Empty ranges are safe:** `lower_bound(v.end(), v.end(), x)` returns `v.end()`, and `lower_bound(v.rend(), v.rend(), x)` returns `v.rend()`. Always check `it != end` before dereferencing `*it`.
- **Reverse iterator index conversion:** If `rit != v.rend()`, its 0-based forward index is `v.rend() - rit - 1` (or `prev(rit.base()) - v.begin()`).
