#include <string>
using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // Check if already fed by a bucket placed at i - 1
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }

                // Prefer placing a bucket to the right (i + 1) to possibly feed i + 2
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    buckets++;
                }
                // Otherwise, place a bucket to the left (i - 1)
                else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    buckets++;
                }
                // Neither side has an available empty spot
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};