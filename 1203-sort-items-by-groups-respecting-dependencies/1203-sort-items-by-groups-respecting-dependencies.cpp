#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }
        int totalGroups = nextGroupId;

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int u = 0; u < n; ++u) {
            int gCurr = group[u];
            for (int prev : beforeItems[u]) {
                itemGraph[prev].push_back(u);
                itemIndegree[u]++;

                int gPrev = group[prev];
                if (gPrev != gCurr) {
                    groupGraph[gPrev].push_back(gCurr);
                    groupIndegree[gCurr]++;
                }
            }
        }

        auto topoSort = [](const vector<vector<int>>& graph, vector<int> indegree) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < static_cast<int>(graph.size()); ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(graph.size());
            while (!q.empty()) {
                int curr = q.front();
                q.pop();
                order.push_back(curr);

                for (int nxt : graph[curr]) {
                    if (--indegree[nxt] == 0) {
                        q.push(nxt);
                    }
                }
            }

            if (order.size() != graph.size()) {
                return {};
            }
            return order;
        };

        vector<int> orderedItems = topoSort(itemGraph, itemIndegree);
        if (orderedItems.empty() && n > 0) {
            return {};
        }

        vector<int> orderedGroups = topoSort(groupGraph, groupIndegree);
        if (orderedGroups.empty() && totalGroups > 0) {
            return {};
        }

        vector<vector<int>> groupItems(totalGroups);
        for (int item : orderedItems) {
            groupItems[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : orderedGroups) {
            for (int item : groupItems[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};