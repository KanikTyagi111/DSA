#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void topoSortBFS(int V, vector<int> adj[], vector<int>& ans) {
    vector<int> inDegree(V, 0);
    queue<int> q;

    // Har vertex ki in-degree calculate karna
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < adj[i].size(); j++) {
            inDegree[adj[i][j]]++;
        }
    }

    // Jinki in-degree 0 hai unhe queue mein daalna
    for (int i = 0; i < V; i++) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int vertex = q.front();
        q.pop();
        ans.push_back(vertex);

        for (int j = 0; j < adj[vertex].size(); j++) {
            int neighbor = adj[vertex][j];
            inDegree[neighbor]--;
            if (inDegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }
}

int main() {
    int V = 6;
    vector<int> adj[V];

    adj[0].push_back(1);
    adj[1].push_back(2);
    adj[2].push_back(3);
    adj[4].push_back(5);
    adj[5].push_back(0);

    vector<int> ans;
    topoSortBFS(V, adj, ans);

    cout << "BFS Topological Sort: ";
    for (int x : ans) {
        cout << x << " ";
    }
    return 0;
}
