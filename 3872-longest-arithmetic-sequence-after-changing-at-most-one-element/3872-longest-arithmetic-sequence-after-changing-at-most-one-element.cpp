class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        // L[i]: length of longest arithmetic subarray ending at i
        vector<int> L(n, 1);
        L[1] = 2;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            } else {
                L[i] = 2;
            }
        }

        // R[i]: length of longest arithmetic subarray starting at i
        vector<int> R(n, 1);
        R[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            } else {
                R[i] = 2;
            }
        }

        int ans = 0;
        for (int i = 0; i < n; ++i) {
            // Option 1: Keep subarray as-is
            ans = max(ans, L[i]);

            // Option 2: Replace nums[i] to extend the left subarray
            if (i > 0) {
                ans = max(ans, L[i - 1] + 1);
            }

            // Option 3: Replace nums[i] to extend the right subarray
            if (i < n - 1) {
                ans = max(ans, R[i + 1] + 1);
            }

            // Option 4: Replace nums[i] to bridge left and right subarrays
            if (i > 0 && i < n - 1) {
                int diff = nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int leftLen = 1;
                    if (i >= 2 && nums[i - 1] - nums[i - 2] == d) {
                        leftLen = L[i - 1];
                    }
                    int rightLen = 1;
                    if (i <= n - 3 && nums[i + 2] - nums[i + 1] == d) {
                        rightLen = R[i + 1];
                    }
                    ans = max(ans, leftLen + 1 + rightLen);
                }
            }
        }

        return ans;
    }
};