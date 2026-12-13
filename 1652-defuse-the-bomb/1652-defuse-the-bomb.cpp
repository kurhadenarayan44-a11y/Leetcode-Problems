class Solution {
public:
    vector<int> decrypt(vector<int>& code, int k) {
        int n = static_cast<int>(code.size());
        vector<int> ans(n, 0);
        if (k == 0) {
            return ans;
        }

        int count = abs(k);
        int windowSum = 0;

        // Initial window:
        // If k > 0 -> next k elements after index 0: indices 1 .. k
        // If k < 0 -> previous |k| elements before index 0: indices (n - count) .. (n - 1)
        if (k > 0) {
            for (int step = 1; step <= count; ++step) {
                windowSum += code[step % n];
            }
        } else {
            for (int step = 1; step <= count; ++step) {
                windowSum += code[(n - step) % n];
            }
        }

        for (int i = 0; i < n; ++i) {
            ans[i] = windowSum;

            if (k > 0) {
                // Slide right: drop index (i + 1), add index (i + 1 + count)
                windowSum -= code[(i + 1) % n];
                windowSum += code[(i + 1 + count) % n];
            } else {
                // Slide left: drop index (i - count + n), add index i
                windowSum -= code[(i - count + n) % n];
                windowSum += code[i];
            }
        }

        return ans;
    }
};