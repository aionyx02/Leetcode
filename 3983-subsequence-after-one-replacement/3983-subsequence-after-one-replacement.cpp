class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        vector<int> pref(n + 1, m + 1);
        pref[0] = 0;
        for (int i = 0; i < n; ++i) {
            int pos = pref[i];
            while (pos < m && t[pos] != s[i]) {
                ++pos;
            }
            if (pos < m) {
                pref[i + 1] = pos + 1;
            } else {
                break;
            }
        }

        if (pref[n] <= m) return true;

        vector<int> suff(n + 1, -1);
        suff[n] = m;
        for (int i = n - 1; i >= 0; --i) {
            if (suff[i + 1] == -1) break;
            int pos = suff[i + 1] - 1;
            while (pos >= 0 && t[pos] != s[i]) {
                --pos;
            }
            if (pos >= 0) {
                suff[i] = pos;
            } else {
                break;
            }
        }

        for (int i = 0; i < n; ++i) {
            int left = pref[i];
            int right = suff[i + 1];
            if (left <= m && right >= 0 && left < right) {
                return true;
            }
        }

        return false;
    }
};