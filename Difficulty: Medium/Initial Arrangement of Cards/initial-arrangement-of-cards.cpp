class Solution {
  public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 1, 0);

        auto add = [&](int idx, int delta) {
            for (; idx <= n; idx += idx & -idx) {
                bit[idx] += delta;
            }
        };

        // Find the 1-based index of the k-th empty slot
        auto findKth = [&](int k) {
            int pos = 0;
            int step = 1;
            while ((step << 1) <= n) step <<= 1;
            for (; step > 0; step >>= 1) {
                if (pos + step <= n && bit[pos + step] < k) {
                    k -= bit[pos + step];
                    pos += step;
                }
            }
            return pos + 1;
        };

        for (int i = 1; i <= n; ++i) {
            add(i, 1);
        }

        vector<int> ans(n);
        int cur = 0; // 0-based rank among currently empty slots

        for (int k = 1; k <= n; ++k) {
            int rem = n - k + 1;
            cur = (cur + k) % rem;
            int slot = findKth(cur + 1); // 1-based index
            ans[slot - 1] = k;
            add(slot, -1);
        }

        return ans;
    }
};