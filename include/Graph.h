#ifndef GRAPH_H
#define GRAPH_H

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

template <typename Weight = int>
class Graph {
private:
    int vertices;
    std::vector<std::vector<std::pair<int, Weight>>> adjList;

    std::vector<Weight> dijkstraShortestPath(int source) const {
        const Weight infinity = std::numeric_limits<Weight>::max();
        std::vector<Weight> dist(vertices, infinity);
        using Entry = std::pair<Weight, int>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
        dist[source] = Weight{};
        pending.push({dist[source], source});

        while (!pending.empty()) {
            Entry current = pending.top();
            pending.pop();
            const Weight& currentDistance = current.first;
            int vertex = current.second;
            if (currentDistance > dist[vertex]) {
                continue;
            }
            for (const auto& neighbor : adjList[vertex]) {
                int next = neighbor.first;
                Weight candidate = dist[vertex] + neighbor.second;
                if (candidate < dist[next]) {
                    dist[next] = candidate;
                    pending.push({candidate, next});
                }
            }
        }
        return dist;
    }

    void dfs(int vertex, std::vector<bool>& visited) const {
        visited[vertex] = true;
        for (const auto& neighbor : adjList[vertex]) {
            if (!visited[neighbor.first]) {
                dfs(neighbor.first, visited);
            }
        }
    }

    Weight kruskalMST() const {
        using Edge = std::pair<Weight, std::pair<int, int>>;
        std::vector<Edge> edges;
        for (int vertex = 0; vertex < vertices; ++vertex) {
            for (const auto& neighbor : adjList[vertex]) {
                if (vertex < neighbor.first) {
                    edges.push_back({neighbor.second, {vertex, neighbor.first}});
                }
            }
        }
        std::sort(edges.begin(), edges.end(),
                  [](const Edge& left, const Edge& right) {
                      return left.first < right.first;
                  });

        std::vector<int> parent(vertices);
        std::vector<int> rank(vertices, 0);
        for (int vertex = 0; vertex < vertices; ++vertex) {
            parent[vertex] = vertex;
        }
        const auto find = [&parent](int vertex) {
            int root = vertex;
            while (parent[root] != root) {
                root = parent[root];
            }
            while (parent[vertex] != vertex) {
                int next = parent[vertex];
                parent[vertex] = root;
                vertex = next;
            }
            return root;
        };

        Weight cost{};
        for (const auto& edge : edges) {
            int first = find(edge.second.first);
            int second = find(edge.second.second);
            if (first == second) {
                continue;
            }
            cost += edge.first;
            if (rank[first] < rank[second]) {
                parent[first] = second;
            } else if (rank[first] > rank[second]) {
                parent[second] = first;
            } else {
                parent[second] = first;
                ++rank[first];
            }
        }
        return cost;
    }

public:
    explicit Graph(int vertexCount)
        : vertices(vertexCount < 0 ? 0 : vertexCount), adjList(vertices) {}

    void addEdge(int first, int second, const Weight& weight) {
        if (first < 0 || first >= vertices || second < 0 || second >= vertices) {
            throw std::out_of_range("Graph vertex is out of range");
        }
        for (const auto& edge : adjList[first]) {
            if (edge.first == second) {
                return;
            }
        }
        adjList[first].emplace_back(second, weight);
        adjList[second].emplace_back(first, weight);
    }

    template <typename EdgeValue>
    void buildGraph(const EdgeValue (*edges)[3], int count) {
        for (int i = 0; i < count; ++i) {
            addEdge(static_cast<int>(edges[i][0]), static_cast<int>(edges[i][1]),
                    static_cast<Weight>(edges[i][2]));
        }
    }

    std::pair<int, int> getSize() const {
        int edgeCount = 0;
        for (const auto& edges : adjList) {
            edgeCount += static_cast<int>(edges.size());
        }
        return {vertices, edgeCount / 2};
    }

    Weight computeShortestPath(int source, int destination) const {
        if (source < 0 || source >= vertices || destination < 0 || destination >= vertices) {
            throw std::out_of_range("Graph vertex is out of range");
        }
        return dijkstraShortestPath(source)[destination];
    }

    Weight computeSpanningTree() const { return kruskalMST(); }

    int findConnectedComponents() const {
        int components = 0;
        std::vector<bool> visited(vertices, false);
        for (int vertex = 0; vertex < vertices; ++vertex) {
            if (!visited[vertex]) {
                dfs(vertex, visited);
                ++components;
            }
        }
        return components;
    }

    void resize(std::size_t newSize) {
        if (newSize > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
            throw std::length_error("Graph is too large");
        }
        adjList.resize(newSize);
        vertices = static_cast<int>(newSize);
    }

    bool insertEdge(int source, int destination, const Weight& weight) {
        if (source < 0 || source >= vertices || destination < 0 || destination >= vertices) {
            return false;
        }
        for (const auto& edge : adjList[source]) {
            if (edge.first == destination) {
                return false;
            }
        }
        addEdge(source, destination, weight);
        return true;
    }

    bool deleteEdge(int source, int destination) {
        if (source < 0 || source >= vertices || destination < 0 || destination >= vertices) {
            return false;
        }
        bool removed = false;
        for (auto it = adjList[source].begin(); it != adjList[source].end(); ++it) {
            if (it->first == destination) {
                adjList[source].erase(it);
                removed = true;
                break;
            }
        }
        for (auto it = adjList[destination].begin(); it != adjList[destination].end(); ++it) {
            if (it->first == source) {
                adjList[destination].erase(it);
                break;
            }
        }
        return removed;
    }

    void printGraph(std::ofstream& output) const {
        for (int vertex = 0; vertex < vertices; ++vertex) {
            output << "Vertex " << vertex << ":\n";
            for (const auto& neighbor : adjList[vertex]) {
                output << " -> " << neighbor.first << " (weight " << neighbor.second << ")\n";
            }
        }
    }
};

#endif // GRAPH_H
