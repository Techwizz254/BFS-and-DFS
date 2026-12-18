#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Graph = std::unordered_map<std::string, std::vector<std::string>>;

// Breadth-First Search (Queue - FIFO)
std::vector<std::string> bfs(const Graph& graph, const std::string& start) {
    std::unordered_set<std::string> visited;
    std::queue<std::string> q;
    std::vector<std::string> order;

    visited.insert(start);
    q.push(start);

    while (!q.empty()) {
        std::string node = q.front();
        q.pop();
        order.push_back(node);

        auto it = graph.find(node);
        if (it == graph.end()) continue;

        for (const auto& neighbor : it->second) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }

    return order;
}

// Helper for Recursive DFS
void dfsRecursiveHelper(const Graph& graph,
                        const std::string& node,
                        std::unordered_set<std::string>& visited,
                        std::vector<std::string>& order) {
    visited.insert(node);
    order.push_back(node);

    auto it = graph.find(node);
    if (it == graph.end()) return;

    for (const auto& neighbor : it->second) {
        if (visited.find(neighbor) == visited.end()) {
            dfsRecursiveHelper(graph, neighbor, visited, order);
        }
    }
}

// Depth-First Search (Recursive)
std::vector<std::string> dfsRecursive(const Graph& graph, const std::string& start) {
    std::unordered_set<std::string> visited;
    std::vector<std::string> order;
    dfsRecursiveHelper(graph, start, visited, order);
    return order;
}

// Depth-First Search (Iterative using explicit stack - LIFO)
std::vector<std::string> dfsIterative(const Graph& graph, const std::string& start) {
    std::unordered_set<std::string> visited;
    std::stack<std::string> st;
    std::vector<std::string> order;

    st.push(start);

    while (!st.empty()) {
        std::string node = st.top();
        st.pop();

        if (visited.find(node) != visited.end()) continue;

        visited.insert(node);
        order.push_back(node);

        auto it = graph.find(node);
        if (it == graph.end()) continue;

        // Push in reverse order so the first neighbor is popped first
        const auto& neighbors = it->second;
        for (auto rit = neighbors.rbegin(); rit != neighbors.rend(); ++rit) {
            if (visited.find(*rit) == visited.end()) {
                st.push(*rit);
            }
        }
    }

    return order;
}

void printOrder(const std::string& label, const std::vector<std::string>& order) {
    std::cout << label << ": ";
    for (size_t i = 0; i < order.size(); ++i) {
        std::cout << order[i] << (i + 1 < order.size() ? " -> " : "");
    }
    std::cout << '\n';
}

int main() {
    Graph sampleGraph = {
        {"A", {"B", "C"}},
        {"B", {"D", "E"}},
        {"C", {"F"}},
        {"D", {}},
        {"E", {"F"}},
        {"F", {}}
    };

    printOrder("BFS", bfs(sampleGraph, "A"));
    printOrder("DFS (recursive)", dfsRecursive(sampleGraph, "A"));
    printOrder("DFS (iterative)", dfsIterative(sampleGraph, "A"));

    return 0;
}
