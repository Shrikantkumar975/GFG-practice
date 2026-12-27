class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long m = (long long)r - l + 1;

        // Maximum possible length is 2*m - 1 (and r must be strictly greater than l)
        if (m < 2 || n > 2 * m - 1) {
            return {-1};
        }

        // Keep the increasing part (including peak) as short as possible
        int inc = max(2LL, (long long)n - m + 1);

        vector<int> res;
        res.reserve(n);

        // Strictly increasing part ending at r
        for (int val = r - inc + 1; val <= r; ++val) {
            res.push_back(val);
        }

        // Strictly decreasing part starting from r - 1
        int rem = n - inc;
        for (int i = 1; i <= rem; ++i) {
            res.push_back(r - i);
        }

        return res;
    }
};