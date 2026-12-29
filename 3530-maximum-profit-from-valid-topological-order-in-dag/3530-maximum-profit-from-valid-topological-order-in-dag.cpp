class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // prereq[v] stores a bitmask of all nodes u with a directed edge u -> v
        vector<int> prereq(n, 0);
        for (const auto& edge : edges) {
            prereq[edge[1]] |= (1 << edge[0]);
        }

        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue;

            // 1-based position for the next node to be placed
            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; ++v) {
                // Node v must not be visited yet, and all its prerequisites must be visited
                if (!(mask & (1 << v)) && (mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | (1 << v);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[v] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};