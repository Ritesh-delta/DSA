class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        if (n <= 3) return n;

        vector<long long> diff(n - 1);

        for (int i = 0; i < n - 1; i++) {
            diff[i] = (long long)nums[i + 1] - nums[i];
        }

        int m = n - 1;

        vector<int> left(m, 1), right(m, 1);

        for (int i = 1; i < m; i++) {
            if (diff[i] == diff[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = m - 2; i >= 0; i--) {
            if (diff[i] == diff[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 2;

        for (int i = 0; i < m; i++) {
            ans = max(ans, left[i] + 2);
        }

        for (int i = 0; i + 1 < m; i++) {

            long long sum = diff[i] + diff[i + 1];

            if (sum % 2 != 0) continue;

            long long d = sum / 2;

            int len = 2;

            if (i > 0 && diff[i - 1] == d) {
                len += left[i - 1];
            }
            if (i + 2 < m && diff[i + 2] == d) {
                len += right[i + 2];
            }

            ans = max(ans, len + 1);
        }

        return min(ans, n);
    }
};
