#include <cmath>
#include <string>

class Solution {
public:
    string resultingString(string s) {
        string ans;
        ans.reserve(s.size());

        for (char c : s) {
            if (!ans.empty()) {
                int diff = std::abs(static_cast<int>(ans.back()) - static_cast<int>(c));
                // Adjacent in the alphabet (|a - b| == 1) or circular wrap-around ('a' and 'z', |'a' - 'z'| == 25)
                if (diff == 1 || diff == 25) {
                    ans.pop_back();
                    continue;
                }
            }
            ans.push_back(c);
        }

        return ans;
    }
};