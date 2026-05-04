#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};

class Solution {
public:
    void clone_bfs() {

    }

    void clone_dfs(Node* node, vector<bool>& visited, vector<Node*>& newNodes) {
        int cur_val = node->val;
        visited[cur_val] = true;

        vector<Node*> new_neighbors;
        for (auto& neighbor : node->neighbors) {
            int neighbor_val = neighbor->val;
            if (!newNodes[neighbor_val]) {
                Node* newNeighbor = new Node(neighbor_val);
                newNodes[neighbor_val] = newNeighbor; //////////
                new_neighbors.push_back(newNeighbor);
            } else new_neighbors.push_back(newNodes[neighbor_val]);
        }

        if (!newNodes[cur_val]) newNodes[cur_val] = new Node(cur_val);
        newNodes[cur_val]->neighbors = new_neighbors;

        for (auto& neighbor : node->neighbors)
            if (!visited[neighbor->val])
                clone_dfs(neighbor, visited, newNodes);
    }

    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        vector<Node*> newNodes(200, nullptr);
        newNodes[1] = new Node(1);
        vector<bool> visited(200, false);
        clone_dfs(node, visited, newNodes);
        return newNodes[1];
    }
};

