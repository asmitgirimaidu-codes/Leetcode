#include <algorithm>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class DSU {
public:
    vector<int> parent, rank;

    DSU(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) swap(ra, rb);
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) ++rank[ra];
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        // Map root -> list of indices in that connected component
        unordered_map<int, vector<int>> components;
        components.reserve(n);
        for (int i = 0; i < n; ++i) {
            components[dsu.find(i)].push_back(i);
        }

        string ans = s;
        for (auto& [root, idxs] : components) {
            string chars;
            chars.reserve(idxs.size());
            for (int idx : idxs) {
                chars.push_back(s[idx]);
            }

            // idxs are already in increasing order, and sorting chars ascending
            // assigns the smallest characters to the earliest positions in the component.
            sort(chars.begin(), chars.end());
            for (size_t k = 0; k < idxs.size(); ++k) {
                ans[idxs[k]] = chars[k];
            }
        }

        return ans;
    }
};