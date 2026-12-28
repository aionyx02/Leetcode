class Solution {
public:
    int numSubarraysWithSum(vector<int>& nums, int goal) {
        if (goal == 0) return atMost(nums, goal);
        return atMost(nums, goal) - atMost(nums, goal - 1);
    }
private:
    int atMost(vector<int>& nums, int k) {
        int n = nums.size();
        int left = 0, right = 0, d = 0, ans = 0;

        while (right < n) {
            int m = nums[right++];
            if (m == 1) {
                d++;
            }

            while (d > k) {
                int l = nums[left++];
                if (l == 1) {
                    d--;
                }
            }

            ans += right - left;
        }
        return ans;
    }
};