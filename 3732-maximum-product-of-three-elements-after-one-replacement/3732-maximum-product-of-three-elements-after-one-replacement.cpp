#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = 0; // Largest |nums[i]|
        long long max2 = 0; // Second largest |nums[i]|

        for (int x : nums) {
            long long val = llabs((long long)x);
            if (val >= max1) {
                max2 = max1;
                max1 = val;
            } else if (val > max2) {
                max2 = val;
            }
        }

        return max1 * max2 * 100000LL;
    }
};