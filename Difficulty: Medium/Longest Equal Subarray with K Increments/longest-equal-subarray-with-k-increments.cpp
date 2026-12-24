class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size();
        deque<int> dq; // stores indices in decreasing order of element values
        long long windowSum = 0;
        int left = 0;
        int maxLen = 0;

        for (int right = 0; right < n; right++) {
            // Maintain decreasing order in the deque
            while (!dq.empty() && arr[dq.back()] <= arr[right]) {
                dq.pop_back();
            }
            dq.push_back(right);
            windowSum += arr[right];

            // Shrink window from the left if operations exceed k
            while (!dq.empty()) {
                long long maxVal = arr[dq.front()];
                long long windowLen = right - left + 1;
                long long ops = maxVal * windowLen - windowSum;

                if (ops > k) {
                    windowSum -= arr[left];
                    if (dq.front() == left) {
                        dq.pop_front();
                    }
                    left++;
                } else {
                    break;
                }
            }

            maxLen = max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};