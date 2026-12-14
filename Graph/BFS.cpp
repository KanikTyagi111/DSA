// Algorithm: BFS

// 1. Start from the first unvisited vertex.
// 2. Create an empty Queue.
// 3. Mark the starting vertex as visited.
// 4. Insert the starting vertex into the Queue.
// 5. Repeat while Queue is not empty:
//    - Remove the front vertex.
//    - Print the vertex.
//    - Traverse all adjacent vertices.
//    - If an adjacent vertex is unvisited, mark it visited and insert it into Queue.
// 6. Check the remaining vertices using a loop.
// 7. If any vertex is unvisited, start BFS again.
// 8. Stop when all vertices are visited.

// Complexity:
// - Time: O(V+2E)
// - Space: O(V)

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void BFS(int start, vector<int> adj[], vector<int>& visited)
{
    queue<int> q;

    visited[start] = 1;
    q.push(start);

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int j = 0; j < adj[node].size(); j++)
        {
            int neighbor = adj[node][j];

            if (!visited[neighbor])
            {
                visited[neighbor] = 1;
                q.push(neighbor);
            }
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

    cout << "BFS Traversal: ";

    for (int i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            BFS(i, adj, visited);
        }
    }

    return 0;
}
