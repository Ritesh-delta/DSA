
class Solution {
public:
    using ll = long long;
    using i128 = __int128_t;

    struct Line {
        ll m, b;

        ll eval(ll x) const {
            return (ll)((i128)m * x + b);
        }
    };

    struct CHT {
        deque<Line> dq;

        // Slopes are inserted in decreasing order.
        void add(ll m, ll b) {
            Line nw = {m, b};

            while (dq.size() >= 2) {
                Line l1 = dq[dq.size() - 2];
                Line l2 = dq[dq.size() - 1];

                i128 left = (i128)(l2.b - l1.b) *
                            (l2.m - nw.m);

                i128 right = (i128)(nw.b - l2.b) *
                             (l1.m - l2.m);

                if (left >= right)
                    dq.pop_back();
                else
                    break;
            }

            dq.push_back(nw);
        }

        // Queries arrive in increasing order.
        ll query(ll x) {
            while (dq.size() >= 2 &&
                   dq[1].eval(x) <= dq[0].eval(x)) {
                dq.pop_front();
            }

            return dq.front().eval(x);
        }

        bool empty() {
            return dq.empty();
        }
    };

    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {

        int n = nums.size();

        vector<ll> P(n + 1, 0);
        vector<ll> C(n + 1, 0);

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        const ll INF = LLONG_MAX / 4;

        vector<vector<ll>> dp(
            n + 1, vector<ll>(n + 1, INF)
        );

        vector<CHT> hull(n + 2);

        dp[0][0] = 0;

        // First subarray starts at index 0.
        hull[1].add(0, 0);

        for (int i = 1; i <= n; i++) {

            // Phase 1: Calculate DP states.
            for (int j = 1; j <= i; j++) {

                if (hull[j].empty())
                    continue;

                ll base = (P[i] + 1LL * k * j) * C[i];

                dp[i][j] = base + hull[j].query(P[i]);
            }

            // Phase 2: Insert lines for future positions.
            for (int j = 1; j <= i; j++) {

                if (dp[i][j] == INF)
                    continue;

                ll m = -C[i];

                ll b = dp[i][j] -
                       1LL * k * (j + 1) * C[i];

                hull[j + 1].add(m, b);
            }
        }

        ll ans = INF;

        for (int j = 1; j <= n; j++) {
            ans = min(ans, dp[n][j]);
        }

        return ans;
    }
};
