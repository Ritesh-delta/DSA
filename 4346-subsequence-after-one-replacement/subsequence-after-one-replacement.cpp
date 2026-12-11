class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();

        int dp0 = 0; 
        int dp1 = 0; 

        for (char c : t) {
            int old0 = dp0;
            int old1 = dp1;
            if (old1 < n && s[old1] == c) {
                dp1 = old1 + 1;
            }
            if (old0 < n) {
                dp1 = max(dp1, old0 + 1);
            }
            if (old0 < n && s[old0] == c) {
                dp0 = old0 + 1;
            }
        }

        return dp0 == n || dp1 == n;
    }
};
