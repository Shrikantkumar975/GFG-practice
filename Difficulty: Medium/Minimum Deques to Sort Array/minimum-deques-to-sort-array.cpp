class Solution {
  public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();
        if (n == 0) return 0;

        // Store (value, original_index) and sort by value
        vector<pair<int, int>> sortedArr(n);
        for (int i = 0; i < n; i++) {
            sortedArr[i] = {arr[i], i};
        }
        sort(sortedArr.begin(), sortedArr.end());

        int deques = 1;
        // false = decreasing phase, true = increasing phase
        bool increasing = false;

        for (int i = 1; i < n; i++) {
            int prevPos = sortedArr[i - 1].second;
            int currPos = sortedArr[i].second;

            if (!increasing) {
                if (currPos > prevPos) {
                    increasing = true;
                }
            } else {
                if (currPos < prevPos) {
                    // Start a new deque
                    deques++;
                    increasing = false;
                }
            }
        }

        return deques;
    }
};