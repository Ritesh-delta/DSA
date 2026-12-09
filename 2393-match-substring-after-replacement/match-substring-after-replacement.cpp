
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        bool can[128][128] = {};

        // Store direct mappings
        for (auto &m : mappings) {
            can[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Check every possible substring
        for (int i = 0; i <= n - m; i++) {

            bool valid = true;

            for (int j = 0; j < m; j++) {

                // Same character OR direct replacement
                if (sub[j] != s[i + j] &&
                    !can[sub[j]][s[i + j]]) {

                    valid = false;
                    break;
                }
            }

            if (valid) return true;
        }

        return false;
    }
};
