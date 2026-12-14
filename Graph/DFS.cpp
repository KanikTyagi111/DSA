// Algorithm: DFS

// 1. Start from the first unvisited vertex.
// 2. Mark the current vertex as visited.
// 3. Print the current vertex.
// 4. Traverse all adjacent vertices.
// 5. If an adjacent vertex is unvisited, recursively call DFS.
// 6. Repeat until all reachable vertices are visited.
// 7. Check the remaining vertices using a loop.
// 8. If any vertex is unvisited, start DFS again.
// 9. Stop when all vertices are visited.

// Complexity:
// - Time: O(V+E)
// - Space: O(V)

#include <iostream>
#include <vector>
using namespace std;

void DFS(int node, vector<int> adj[], vector<int>& visited)
{
    visited[node] = 1;
    cout << node << " ";

    for (int j = 0; j < adj[node].size(); j++)
    {
        int neighbor = adj[node][j];

        if (!visited[neighbor])
        {
            DFS(neighbor, adj, visited);
        }
    }
}

int main()
{
    int V = 5;
    vector<int> adj[V];

    adj[0].push_back(1);
    adj[0].push_back(2);

    adj[1].push_back(0);
    adj[1].push_back(3);

    adj[2].push_back(0);
    adj[2].push_back(4);

    adj[3].push_back(1);
    adj[4].push_back(2);

    vector<int> visited(V, 0);

    cout << "DFS Traversal: ";

    for (int i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            DFS(i, adj, visited);
        }
    }

    return 0;
}
