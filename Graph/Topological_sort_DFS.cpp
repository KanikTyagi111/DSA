#include <iostream>
#include <vector>
#include <stack>
using namespace std;

void DFS(int node, vector<int> adj[], vector<bool>& visited, stack<int>& s) {
    visited[node] = true;

    for (int j = 0; j < adj[node].size(); j++) {
        int neighbor = adj[node][j];
        if (!visited[neighbor]) {
            DFS(neighbor, adj, visited, s);
        }
    }

    s.push(node);
}

void topoSortDFS(int V, vector<int> adj[], vector<int>& ans) {
    vector<bool> visited(V, false);
    stack<int> s;

    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            DFS(i, adj, visited, s);
        }
    }

    while (!s.empty()) {
        ans.push_back(s.top());
        s.pop();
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
    topoSortDFS(V, adj, ans);

    cout << "DFS Topological Sort: ";
    for (int x : ans) {
        cout << x << " ";
    }
    return 0;
}
