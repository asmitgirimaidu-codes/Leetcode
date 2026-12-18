class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> preN(n + 1, 0), preC(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            preN[i + 1] = preN[i] + nums[i];
            preC[i + 1] = preC[i] + cost[i];
        }
        
        // dp[l] = minimum cost to divide the suffix nums[l..n-1]
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;
        
        for (int l = n - 1; l >= 0; --l) {
            long long suffixCostPenalty = k * (preC[n] - preC[l]);
            for (int r = l; r < n; ++r) {
                long long currentSubarrayCost = preN[r + 1] * (preC[r + 1] - preC[l]);
                dp[l] = min(dp[l], currentSubarrayCost + suffixCostPenalty + dp[r + 1]);
            }
        }
        
        return dp[0];
    }
};