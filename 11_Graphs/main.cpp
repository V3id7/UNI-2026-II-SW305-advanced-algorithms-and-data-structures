#include <iostream>
#include <span>
#include <format>
#include <vector>
#include <queue>
#include <algorithm>
#include <array>
#include <utility> // added by me


// Visit a node, then recursively explore its neighbours.
// The visited table prevents processing the same node more than once.
static void dfs_without_weights(int s, std::span<const std::vector<int>> adj, std::vector<bool>& visited)
{
    if(visited[s]) return;

    visited[s] = true;

    // Process the current node by printing its identifier.
    std::cout<< s << " ";

    // Explore neighbours in the order stored in the adjacency list.
    for(int u: adj[s])
    {
        dfs_without_weights(u, adj, visited);
    }

}


// Prepare the visited table and start the recursive depth-first traversal.
static void dfs_without_weights_recursive(const int init, const std::span<const std::vector<int>> adj)
{
    std::vector<bool> visited(adj.size(), false);

    std::cout << "\n--- Starting recursive DFS ---" << std::endl;
    std::cout << std::format("Starting node: {}", init) << std::endl;
    std::cout << "Visit order follows the stored neighbour order." << std::endl;

    std::cout<<"DFS Recursive: ";
    dfs_without_weights(init, adj, visited);
    std::cout<< std::endl;

    std::cout << "--- Recursive DFS complete ---" << std::endl;
}


// Build an unweighted, undirected graph and traverse it using DFS.
static void graphs_example_1()
{
    std::cout << "\n========== Graph example 1: DFS without weights ==========" << std::endl;

    // Each array index identifies a node; its vector stores adjacent nodes.
    // Index 0 is unused in this example.
    std::cout << "\n--- Building the adjacency lists ---" << std::endl;

    std::array<std::vector<int>, 6> adj;

    adj[1].push_back(2);
    adj[1].push_back(4);

    adj[2].push_back(1);
    adj[2].push_back(3);
    adj[2].push_back(5);

    adj[3].push_back(2);
    adj[3].push_back(5);

    adj[4].push_back(1);

    adj[5].push_back(2);
    adj[5].push_back(3);

    dfs_without_weights_recursive(1, adj);

}


// Each pair stores a neighbouring node and the weight of the edge leading to it.
using pair = std::pair<int, int>;


// Traverse the graph using DFS and accumulate weights along the DFS tree path.
// These accumulated costs are not necessarily shortest-path costs.
static void dfs_with_weights(int s, int accumulated_cost, std::span<const std::vector<pair>> adj, std::vector<bool>& visited)
{
    if(visited[s]) return;

    visited[s] = true;

    std::cout<<std::format("Visited node: {:d} | Accumulated cost from the start: {:d}", s, accumulated_cost)<<std::endl;

    // Explore each unvisited neighbour with the current cost plus its edge weight.
    for(auto [u,peso] : adj[s])
    {
        if(!visited[u]){

            std::cout << std::format(
                    "Follow edge {} -> {} | Edge weight: {} | Next accumulated cost: {}",
                    s, u, peso, accumulated_cost + peso)
                      << std::endl;

            dfs_with_weights(u, accumulated_cost + peso, adj, visited);
        }
    }
}


// Prepare the visited table and begin with an accumulated cost of zero.
static void dfs_with_weights_recursive(const int init, const std::span<const std::vector<pair>> adj)
{
    std::vector<bool> visited(adj.size(), false);

    std::cout << "\n--- Starting recursive DFS with edge weights ---" << std::endl;
    std::cout << "Costs follow the DFS traversal path; DFS does not minimise them." << std::endl;

    std::cout<<std::format("Recursive DFS from node {:d}", init)<<std::endl;

    dfs_with_weights(init, 0, adj, visited);

    std::cout << "--- Weighted DFS complete ---" << std::endl;
}


// Build a directed, weighted graph and trace accumulated costs during DFS.
static void graphs_example_2()
{
    std::cout << "\n========== Graph example 2: DFS with weights ==========" << std::endl;

    // Each pair represents an outgoing edge: (destination, weight).
    // Index 0 is unused in this example.
    std::cout << "\n--- Building the weighted adjacency lists ---" << std::endl;

    std::array<std::vector<pair>, 5> adj;

    adj[1].emplace_back(2,5);

    adj[2].emplace_back(3,7);
    adj[2].emplace_back(4,6);

    adj[3].emplace_back(4,5);

    adj[4].emplace_back(1,2);

    dfs_with_weights_recursive(1, adj);

}


// Store the BFS distances, discovery flags and parent links.
struct BfsResult{
    std::vector<int> distance;
    std::vector<bool> visited;
    std::vector<int> parents;
};


// Explore nodes in breadth-first order using a queue.
// For an unweighted graph, distance records the minimum number of edges from init.
static BfsResult bfs(int init, const std::span<const std::vector<int>>& adj)
{
    std::cout << "\n--- Preparing BFS tables and queue ---" << std::endl;

    std::vector<int> distance(adj.size(), -1);
    std::vector<bool> visited(adj.size(), false);
    std::vector<int> parents(adj.size(), -1);

    visited[init] = true;
    distance[init] = 0;

    std::queue<int> q;
    q.push(init);

    std::cout << "Distances and parents start at -1." << std::endl;
    std::cout << "The starting node is marked visited, assigned distance 0 and queued." << std::endl;

    std::cout<<std::format("Starting node: {:d}", init)<<std::endl;


    std::cout << "\n--- Processing queued nodes ---" << std::endl;

    while(!q.empty())
    {
        // Remove the oldest queued node and inspect its neighbours.
        int s = q.front();
        q.pop();

        std::cout << "\n";
        std::cout<<std::format("Current node: {:d} -> ", s);

        for(int u: adj[s])
        {
            if(visited[u]) continue;

            // Mark nodes when they are discovered so they are queued only once.
            visited[u] = true;
            distance[u] = distance[s] + 1;
            parents[u] = s;
            q.push(u);

            std::cout<<std::format("Adjacent node: {:d}, distance from the start: {:d} | ", u,  distance[u]);

        }

        std::cout<<std::endl;
    }

    std::cout<<std::endl;
    std::cout << "--- BFS complete: returning distances, visited flags and parents ---" << std::endl;

    return {std::move(distance), std::move(visited), std::move(parents)};
}


// Follow parent links backwards from the target, then reverse the collected path.
// The caller must provide a valid target and parent chain.
static std::vector<int> describe_path(int target, const std::span<const int>& parents)
{
    std::cout << "\n--- Reconstructing the path from parent links ---" << std::endl;

    if(target < 0 || parents.size() < target)
    {
        std::cout << "The target was rejected by the bounds check." << std::endl;

        return {};
    }

    std::vector<int> path;

    for(int i = target; i != -1; i = parents[i])
    {
        std::cout << std::format("Following parent links: add node {}", i) << std::endl;

        path.push_back(i);
    }

    std::cout << "Reverse the collected nodes to display the path from start to target." << std::endl;

    std::ranges::reverse(path);

    return path;
}


// Use BFS to calculate distances and reconstruct a path between two nodes.
static void graphs_example_3()
{
    std::cout << "\n========== Graph example 3: BFS distances and path reconstruction ==========" << std::endl;

    // Build an unweighted, undirected graph.
    // Index 0 is unused in this example.
    std::cout << "\n--- Building the adjacency lists ---" << std::endl;

    std::array<std::vector<int>, 7> adj;

    adj[1].push_back(4);
    adj[1].push_back(2);

    adj[2].push_back(1);
    adj[2].push_back(5);
    adj[2].push_back(3);

    adj[3].push_back(2);
    adj[3].push_back(6);

    adj[4].push_back(1);

    adj[5].push_back(2);
    adj[5].push_back(6);

    adj[6].push_back(3);
    adj[6].push_back(5);


    int init = 4, target = 5;

    std::cout << std::format("\nStarting node: {} | Target node: {}", init, target)
              << std::endl;

    auto [distance, visited, parents] = bfs(init, adj);


    // Report the minimum number of edges needed to reach each node.
    std::cout << "\n--- Minimum distances from the starting node ---" << std::endl;
    std::cout << "A distance of -1 means the node was not reached." << std::endl;

    for(int i =1; i<distance.size(); i++)
    {
        std::cout<< std::format("Distance to node {:d} -> {:d} edges", i, distance[i])<<std::endl;
    }


    // Reconstruct the route to the selected target using the BFS parent links.
    auto path = describe_path(target, parents);

    if(path.empty())
    {
        return;
    }


    std::cout << "\n--- Reconstructed path ---" << std::endl;

    std::cout<<"Path: ";

    for(int u: path)
    {
        std::cout<<u<< " ";
    }

    std::cout<<std::endl;
}


int main()
{

    std::cout<<"Graphs!!!"<<std::endl;

    graphs_example_1();

    graphs_example_2();

    graphs_example_3();

    return 0;
}