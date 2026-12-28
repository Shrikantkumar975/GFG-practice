class Solution {
  public:
    int subarrayRanges(vector<int>& arr) {
        int n = arr.size();
        long long totalMax = 0, totalMin = 0;
        stack<int> st;

        // 1. Sum of subarray minimums
        for (int i = 0; i <= n; i++) {
            while (!st.empty() && (i == n || arr[st.top()] >= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                long long count = 1LL * (mid - left) * (right - mid);
                totalMin += count * arr[mid];
            }
            st.push(i);
        }

        // Clear stack for reuse
        while (!st.empty()) st.pop();

        // 2. Sum of subarray maximums
        for (int i = 0; i <= n; i++) {
            while (!st.empty() && (i == n || arr[st.top()] <= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                long long count = 1LL * (mid - left) * (right - mid);
                totalMax += count * arr[mid];
            }
            st.push(i);
        }

        return static_cast<int>(totalMax - totalMin);
    }
};