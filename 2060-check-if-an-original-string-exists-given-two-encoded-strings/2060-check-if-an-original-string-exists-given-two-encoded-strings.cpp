class Solution {
    bool memo[41][41][2000];
    bool visited[41][41][2000];

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n1 = s1.size(), n2 = s2.size();
        if (i == n1 && j == n2) {
            return diff == 0;
        }

        int offset = diff + 1000;
        if (visited[i][j][offset]) {
            return memo[i][j][offset];
        }
        visited[i][j][offset] = true;

        bool res = false;

        // Expand digit block in s1 when s1 is not ahead
        if (i < n1 && isdigit(s1[i]) && diff <= 0) {
            int val = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + val)) {
                    res = true;
                    break;
                }
            }
        }
        // Expand digit block in s2 when s2 is not ahead
        else if (j < n2 && isdigit(s2[j]) && diff >= 0) {
            int val = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - val)) {
                    res = true;
                    break;
                }
            }
        }
        // Both aligned: characters must match
        else if (diff == 0) {
            if (i < n1 && j < n2 && s1[i] == s2[j]) {
                res = dfs(s1, s2, i + 1, j + 1, 0);
            }
        }
        // s1 has wildcards ahead: consume a letter from s2
        else if (diff > 0) {
            if (j < n2) {
                res = dfs(s1, s2, i, j + 1, diff - 1);
            }
        }
        // s2 has wildcards ahead: consume a letter from s1
        else { // diff < 0
            if (i < n1) {
                res = dfs(s1, s2, i + 1, j, diff + 1);
            }
        }

        return memo[i][j][offset] = res;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(visited, false, sizeof(visited));
        return dfs(s1, s2, 0, 0, 0);
    }
};