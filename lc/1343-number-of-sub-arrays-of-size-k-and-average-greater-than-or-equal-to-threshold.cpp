class Solution {
  public:
  int numOfSubarrays(vector<int>& arr, int k, int threshold) {
    int sum = 0;
    // first window.
    for (int i = 0; i < k; i++) sum += arr[i];

    int countSubarr = 0;
    if (sum / k >= threshold) countSubarr++;

    // slide the window.
    for (int i = k; i < arr.size(); i++) {
      sum = sum - arr[i - k] + arr[i];
      if (sum / k >= threshold) {
        countSubarr++;
      }
    }

    return countSubarr;
  }
};
