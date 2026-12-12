class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end(), [](int a, int b) {
            return llabs(a) > llabs(b);
        });

        return abs(nums[0] * 1LL * nums[1] * 1e5);
    }
};