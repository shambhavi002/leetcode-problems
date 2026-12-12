
class Solution {
public:
    vector<int> topoSort(
        int total,
        vector<vector<int>>& adj,
        vector<int> indegree
    ) {
        queue<int> q;

        for (int i = 0; i < total; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (order.size() != total) {
            return {};
        }

        return order;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        // Assign unique groups to ungrouped items.
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Store items belonging to each group.
        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Build item and group graphs.
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int v = 0; v < n; v++) {
            for (int u : beforeItems[v]) {

                // Dependency: u must come before v.
                itemAdj[u].push_back(v);
                itemIndegree[v]++;

                // Add inter-group dependency.
                if (group[u] != group[v]) {
                    groupAdj[group[u]].push_back(group[v]);
                    groupIndegree[group[v]]++;
                }
            }
        }

        // Topologically sort groups.
        vector<int> groupOrder =
            topoSort(m, groupAdj, groupIndegree);

        if (groupOrder.empty()) {
            return {};
        }

        vector<int> answer;

        // Topologically sort items inside each group.
        for (int g : groupOrder) {
            vector<int> items;

            // Find items with zero internal indegree.
            queue<int> q;
            int count = 0;

            for (int u : groupItems[g]) {
                int degree = 0;

                // Count only dependencies from the same group.
                for (int v : beforeItems[u]) {
                    if (group[v] == g) {
                        degree++;
                    }
                }

                if (degree == 0) {
                    q.push(u);
                }
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                items.push_back(u);

                for (int v : itemAdj[u]) {
                    if (group[v] == g) {
                        // Process only same-group edges.
                        // Use a separate internal indegree below.
                    }
                }
            }

            // Check internal ordering using a proper
            // per-group indegree array.
            vector<int> indegree(n, 0);

            for (int u : groupItems[g]) {
                for (int v : beforeItems[u]) {
                    if (group[v] == g) {
                        indegree[u]++;
                    }
                }
            }

            queue<int> q2;

            for (int u : groupItems[g]) {
                if (indegree[u] == 0) {
                    q2.push(u);
                }
            }

            items.clear();

            while (!q2.empty()) {
                int u = q2.front();
                q2.pop();

                items.push_back(u);

                for (int v : itemAdj[u]) {
                    if (group[v] == g) {
                        indegree[v]--;

                        if (indegree[v] == 0) {
                            q2.push(v);
                        }
                    }
                }
            }

            // A cycle exists inside this group.
            if (items.size() != groupItems[g].size()) {
                return {};
            }

            answer.insert(answer.end(), items.begin(), items.end());
        }

        return answer;
    }
};
