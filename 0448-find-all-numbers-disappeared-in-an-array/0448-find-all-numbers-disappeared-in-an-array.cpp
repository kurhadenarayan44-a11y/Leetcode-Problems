class Solution {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        int n = nums.size();

        // mark numbers
        for (int i = 0; i < n; i++) {
    int idx = (nums[i] - 1) % n;
    if (nums[idx] <= n) {
        nums[idx] += n;
    }
}

        // count missing
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] <= n)
                cnt++;
        }

        vector<int> ans(cnt);
        int k = 0;

        for (int i = 0; i < n; i++) {
            if (nums[i] <= n) {
                ans[k++] = i + 1;
            }
        }

        return ans;
    }
};
