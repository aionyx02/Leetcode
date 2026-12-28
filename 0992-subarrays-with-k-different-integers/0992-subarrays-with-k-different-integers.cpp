class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }

private:
    int atMost(vector<int>& nums, int k) {
        if (k == 0) return 0;
        int n = nums.size();
        vector<int> count(n + 1, 0);
        int left = 0, right = 0, diff = 0, ans = 0;

        while (right < n) {
            int m = nums[right++];
            if (count[m] == 0) {
                diff++;
            }
            count[m]++;

            while (diff > k) {
                int l = nums[left++];
                if (--count[l] == 0) {
                    diff--;
                }
            }

            ans += right - left;
        }
        return ans;
    }
};