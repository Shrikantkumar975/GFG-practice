class Solution {
  public:
    int minTime(vector<int>& times) {
        sort(times.begin(), times.end());
        int n = times.size();
        int total = 0;

        while (n >= 4) {
            // Option 1: Fastest escorts the two slowest individually
            int option1 = times[n - 1] + times[n - 2] + 2 * times[0];
            // Option 2: Two fastest go first, then two slowest go together
            int option2 = times[n - 1] + times[0] + 2 * times[1];

            total += min(option1, option2);
            n -= 2;
        }

        if (n == 3) {
            total += times[0] + times[1] + times[2];
        } else if (n == 2) {
            total += times[1];
        } else if (n == 1) {
            total += times[0];
        }

        return total;
    }
};