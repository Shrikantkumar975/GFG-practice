class Solution {
  public:
    const long long MOD = 1e9 + 7;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

    long long modInv(long long x) {
        return modPow(x, MOD - 2);
    }

    int findNthTerm(int n, vector<int>& arr) {
        int k = arr.size();
        vector<long long> F(n + 1);

        long long prod = 1;
        for (int i = 0; i < k; i++) {
            F[i] = arr[i] % MOD;
            prod = (prod * F[i]) % MOD;
        }

        // F(k) is the product of the first k terms
        F[k] = prod;

        // Compute F(k+1) through F(n) using sliding window product
        for (int i = k + 1; i <= n; i++) {
            long long prev = F[i - 1];
            long long out = F[i - k - 1];
            F[i] = (prev * prev) % MOD;
            F[i] = (F[i] * modInv(out)) % MOD;
        }

        return (int)F[n];
    }
};