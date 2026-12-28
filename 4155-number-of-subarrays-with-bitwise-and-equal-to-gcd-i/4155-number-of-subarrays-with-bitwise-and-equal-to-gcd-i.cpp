class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        int n = nums.size();
        int LOG = 32 - __builtin_clz(n);
        
        vector<int> lg(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i / 2] + 1;

        vector<vector<int>> and_st(LOG, vector<int>(n));
        vector<vector<int>> gcd_st(LOG, vector<int>(n));
        for (int i = 0; i < n; ++i) {
            and_st[0][i] = nums[i];
            gcd_st[0][i] = nums[i];
        }
        for (int k = 1; k < LOG; ++k) {
            int len = 1 << (k - 1);
            for (int i = 0; i + (1 << k) <= n; ++i) {
                and_st[k][i] = and_st[k - 1][i] & and_st[k - 1][i + len];
                gcd_st[k][i] = std::gcd(gcd_st[k - 1][i], gcd_st[k - 1][i + len]);
            }
        }

        auto query_and = [&](int l, int r) {
            int k = lg[r - l + 1];
            return and_st[k][l] & and_st[k][r - (1 << k) + 1];
        };
        auto query_gcd = [&](int l, int r) {
            int k = lg[r - l + 1];
            return std::gcd(gcd_st[k][l], gcd_st[k][r - (1 << k) + 1]);
        };

        long long ans = 0;
        for (int l = 0; l < n; ++l) {
            int r = l;
            while (r < n) {
                int cur_and = query_and(l, r);
                int cur_gcd = query_gcd(l, r);

                int lo = r, hi = n - 1, far = r;
                while (lo <= hi) {
                    int mid = lo + (hi - lo) / 2;
                    if (query_and(l, mid) == cur_and && query_gcd(l, mid) == cur_gcd) {
                        far = mid;
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }

                if (cur_and == cur_gcd) {
                    ans += (far - r + 1);
                }
                r = far + 1;
            }
        }
        return ans;
    }
};