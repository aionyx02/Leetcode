class Solution {
public:
    int characterReplacement(string s, int k) {
        int n = s.size();
        int ans = 0;
        int left = 0;
        vector<int> freq(26, 0);

        for (int right = 0; right < n; right++) {
            freq[s[right] - 'A']++;

            int max_freq = *max_element(freq.begin(), freq.end());
            while ((right - left + 1) - max_freq > k) {
                freq[s[left] - 'A']--;
                left++;
                max_freq = *max_element(freq.begin(), freq.end());
            }

            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};