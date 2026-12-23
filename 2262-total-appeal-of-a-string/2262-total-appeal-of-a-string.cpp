class Solution {
public:
    long long appealSum(string s) {
        long long totalAppeal = 0;
        long long currentAppeal = 0;
        vector<int> lastPos(26, -1);

        for (int i = 0; i < s.length(); ++i) {
            int c = s[i] - 'a';
            currentAppeal += (i - lastPos[c]);
            lastPos[c] = i;
            totalAppeal += currentAppeal;
        }

        return totalAppeal;
    }
};