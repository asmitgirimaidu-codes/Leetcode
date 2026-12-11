#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        // If s is longer than t, it can never become a subsequence of t
        if (n > m) {
            return false;
        }

        // prefEnd[i]: smallest index in t (0..m) such that s[0..i-1] is a
        // subsequence of t[0..prefEnd[i]-1]. Returns -1 if impossible.
        vector<int> prefEnd(n + 1, -1);
        prefEnd[0] = 0;

        int tPtr = 0;
        for (int i = 0; i < n; ++i) {
            while (tPtr < m && t[tPtr] != s[i]) {
                ++tPtr;
            }
            if (tPtr == m) {
                break; // s[0..i] cannot be matched in t
            }
            ++tPtr;
            prefEnd[i + 1] = tPtr;
        }

        // If the entire s already matches as a subsequence of t ("at most one" replacement)
        if (prefEnd[n] != -1) {
            return true;
        }

        // sufStart[i]: largest index in t (0..m) such that s[i..n-1] is a
        // subsequence of t[sufStart[i]..m-1]. Returns -1 if impossible.
        vector<int> sufStart(n + 1, -1);
        sufStart[n] = m;

        tPtr = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (tPtr >= 0 && t[tPtr] != s[i]) {
                --tPtr;
            }
            if (tPtr < 0) {
                break; // s[i..n-1] cannot be matched in t
            }
            sufStart[i] = tPtr;
            --tPtr;
        }

        // Try replacing s[i] for each index i in [0, n - 1]
        for (int i = 0; i < n; ++i) {
            int leftEnd = prefEnd[i];      // s[0..i-1] matched in t[0..leftEnd-1]
            int rightStart = sufStart[i + 1]; // s[i+1..n-1] matched in t[rightStart..m-1]

            if (leftEnd != -1 && rightStart != -1 && leftEnd < rightStart) {
                // At least one character t[leftEnd] lies strictly between the matched
                // prefix and suffix, so replacing s[i] with t[leftEnd] works.
                return true;
            }
        }

        return false;
    }
};