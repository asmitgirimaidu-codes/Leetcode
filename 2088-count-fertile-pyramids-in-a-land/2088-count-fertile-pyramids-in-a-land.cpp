#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        if (m < 2 || n < 3) {
            return 0;
        }

        int total = 0;

        // 1. Count regular pyramids (apex at top, expanding downward)
        vector<vector<int>> down(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    down[r][c] = 0;
                } else if (r == m - 1 || c == 0 || c == n - 1) {
                    down[r][c] = 1;
                } else {
                    down[r][c] = 1 + min({down[r + 1][c - 1], down[r + 1][c], down[r + 1][c + 1]});
                }
                if (down[r][c] > 1) {
                    total += down[r][c] - 1;
                }
            }
        }

        // 2. Count inverse pyramids (apex at bottom, expanding upward)
        vector<vector<int>> up(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    up[r][c] = 0;
                } else if (r == 0 || c == 0 || c == n - 1) {
                    up[r][c] = 1;
                } else {
                    up[r][c] = 1 + min({up[r - 1][c - 1], up[r - 1][c], up[r - 1][c + 1]});
                }
                if (up[r][c] > 1) {
                    total += up[r][c] - 1;
                }
            }
        }

        return total;
    }
};