class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
        int count = 0;
        int n = nums.size();
        int left = 0, right = 0;
        int ans = 0;

        while (right < n) {
            int m = nums[right];
            if (m == 0) count++;
            right++;
            //cout << 'count: ' << count << '\tright: '<< right << endl;
            while (count > k) {
                m = nums[left];
                if (m == 0)
                    count--;
                left++;
            }
            ans = max(ans, right - left);
        }

        return ans;
    }
};