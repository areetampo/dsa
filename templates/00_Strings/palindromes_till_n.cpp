/**
 * Generates all palindromes in [0, n] in increasing order.
 *
 * Generate each palindrome by mirroring its first half:
 * - Even length: mirror the entire first half.
 * - Odd length: mirror the first half excluding its last digit.
 *
 * Time: O(P * log(n)), Space: O(P).
 */
vector<int64_t> palindromes(int64_t n) {
  vector<int64_t> p;
  if (n < 0) return p;
  p.push_back(0);

  string s = to_string(n);
  int max_d = s.size();

  for (int d = 1; d <= max_d; d++) {
    int h = (d + 1) / 2;
    int lo = (d == 1 ? 1 : pow(10, h - 1));
    int hi = pow(10, h);

    for (int x = lo; x < hi; x++) {
      string t = to_string(x);
      string r = t.substr(0, d % 2 ? h - 1 : h);
      reverse(r.begin(), r.end());

      t += r;
      if (stoll(t) > n) break;
      p.push_back(stoll(t));
    }
  }

  return p;
}
