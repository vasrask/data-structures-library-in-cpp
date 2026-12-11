#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AVLTree.h"
#include "DisjointSet.h"
#include "Graph.h"
#include "HashTable.h"
#include "MaxHeap.h"
#include "MinHeap.h"

namespace {
int failures = 0;

void check(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << std::endl;
        ++failures;
    }
}

template <typename Exception, typename Function>
void checkThrows(Function function, const std::string& message) {
    try {
        function();
    } catch (const Exception&) {
        return;
    } catch (...) {
        std::cerr << "FAIL: wrong exception type for " << message << std::endl;
        ++failures;
        return;
    }
    std::cerr << "FAIL: expected exception for " << message << std::endl;
    ++failures;
}

void testHeaps() {
    MinHeap<int> minHeap;
    MaxHeap<int> maxHeap;

    check(minHeap.getSize() == 0, "empty min heap size");
    check(maxHeap.getSize() == 0, "empty max heap size");
    checkThrows<std::runtime_error>(
        [&]() { minHeap.findMin(); }, "empty min heap findMin");
    checkThrows<std::runtime_error>(
        [&]() { minHeap.extract(MinHeap<int>::compare); }, "empty min heap extract");
    checkThrows<std::runtime_error>(
        [&]() { maxHeap.findMax(); }, "empty max heap findMax");

    const int values[] = {7, 2, 9, 2, 5, 1, 1, 7};
    minHeap.buildHeap(values, 8, MinHeap<int>::compare);
    maxHeap.buildHeap(values, 8, MaxHeap<int>::compare);
    check(minHeap.findMin() == 1, "min heap normal minimum");
    check(maxHeap.findMax() == 9, "max heap normal maximum");
    check(minHeap.extract(MinHeap<int>::compare) == 1, "min heap duplicate extraction");
    check(maxHeap.extract(MaxHeap<int>::compare) == 9, "max heap extraction");
    check(minHeap.getSize() == 7, "min heap size after extract");

    const int count = 10000;
    std::vector<int> large(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        large[static_cast<std::size_t>(i)] = (i * 7919) % 1000;
    }
    minHeap.buildHeap(large.data(), count, MinHeap<int>::compare);
    maxHeap.buildHeap(large.data(), count, MaxHeap<int>::compare);
    check(minHeap.getSize() == count, "large min heap size");
    check(maxHeap.getSize() == count, "large max heap size");
    check(minHeap.findMin() == 0, "large min heap minimum");
    check(maxHeap.findMax() >= 990, "large max heap maximum");

    checkThrows<std::invalid_argument>(
        [&]() { minHeap.buildHeap(large.data(), -1, MinHeap<int>::compare); },
        "negative heap build size");
}

void testAvlTree() {
    AVLTree<int> tree;
    check(tree.getSize() == 0, "empty AVL size");
    check(tree.search(10) == "FAILURE", "empty AVL search");
    checkThrows<std::runtime_error>(
        [&]() { tree.findMin(); }, "empty AVL findMin");

    const int values[] = {50, 30, 70, 20, 40, 60, 80, 30};
    tree.buildTree(values, 8);
    check(tree.getSize() == 7, "AVL duplicate insertion");
    check(tree.findMin() == 20, "AVL normal minimum");
    check(tree.search(40) == "SUCCESS", "AVL existing search");
    check(tree.search(99) == "FAILURE", "AVL missing search");
    tree.deleteNode(30);
    tree.deleteNode(30);
    check(tree.search(30) == "FAILURE", "AVL duplicate deletion");

    const int count = 10000;
    std::vector<int> large(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        large[static_cast<std::size_t>(i)] = i;
    }
    tree.buildTree(large.data(), count);
    check(tree.getSize() == count, "large AVL size");
    check(tree.findMin() == 0, "large AVL minimum");
    check(tree.search(count - 1) == "SUCCESS", "large AVL search");
    tree.deleteNode(count - 1);
    check(tree.search(count - 1) == "FAILURE", "large AVL deletion");

    const int replacement[] = {3, 1};
    tree.buildTree(replacement, 2);
    check(tree.getSize() == 2, "AVL rebuild replaces old values");
    checkThrows<std::invalid_argument>(
        [&]() { tree.buildTree(replacement, -1); }, "negative AVL build size");
}

void testHashTable() {
    checkThrows<std::invalid_argument>(
        [&]() { HashTable<int> table(0); }, "zero hash table capacity");

    HashTable<int> table(10);
    check(table.getSize() == 0, "empty hash table size");
    check(table.search(42) == "FAILURE", "empty hash table search");
    table.insert(42);
    table.insert(42);
    table.insert(7);
    check(table.getSize() == 3, "hash table duplicate size");
    check(table.search(42) == "SUCCESS", "hash table duplicate search");

    const int count = 20000;
    std::vector<int> large(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        large[static_cast<std::size_t>(i)] = i % 100;
    }
    table.buildTable(large.data(), count);
    check(table.getSize() == count, "large hash table size");
    check(table.search(99) == "SUCCESS", "large hash table search");

    const int replacement[] = {5, 5};
    table.buildTable(replacement, 2);
    check(table.getSize() == 2, "hash table rebuild count");
    check(table.search(99) == "FAILURE", "hash table rebuild removes old values");
    checkThrows<std::invalid_argument>(
        [&]() { table.buildTable(replacement, -1); }, "negative hash build size");
}

void testGraph() {
    Graph<int> empty(0);
    check(empty.getSize() == std::pair<int, int>(0, 0),
          "empty graph size");
    check(empty.findConnectedComponents() == 0, "empty graph components");
    check(empty.computeSpanningTree() == 0, "empty graph spanning tree");
    checkThrows<std::out_of_range>(
        [&]() { empty.computeShortestPath(0, 0); }, "empty graph shortest path");

    Graph<int> graph(5);
    check(graph.insertEdge(0, 1, 4), "graph normal edge insert");
    check(!graph.insertEdge(0, 1, 9), "graph duplicate edge insert");
    graph.insertEdge(1, 2, 2);
    graph.insertEdge(2, 3, 1);
    graph.insertEdge(3, 4, 3);
    check(graph.getSize() == std::pair<int, int>(5, 4), "graph normal size");
    check(graph.computeShortestPath(0, 4) == 10, "graph shortest path");
    check(graph.computeSpanningTree() == 10, "graph spanning tree");
    check(graph.findConnectedComponents() == 1, "graph connected components");
    check(!graph.insertEdge(-1, 0, 1), "graph negative vertex insert");
    check(!graph.deleteEdge(0, 99), "graph invalid edge delete");
    check(graph.deleteEdge(3, 4), "graph normal edge delete");
    check(!graph.deleteEdge(3, 4), "graph duplicate edge delete");
    check(graph.findConnectedComponents() == 2, "graph disconnected components");

    checkThrows<std::out_of_range>(
        [&]() { graph.addEdge(-1, 0, 1); }, "graph out-of-range addEdge");

    const int count = 5000;
    Graph<int> large(count);
    for (int i = 0; i + 1 < count; ++i) {
        large.insertEdge(i, i + 1, 1);
    }
    check(large.computeShortestPath(0, count - 1) == count - 1,
          "large graph shortest path");
    check(large.computeSpanningTree() == count - 1,
          "large graph spanning tree");
    check(large.findConnectedComponents() == 1,
          "large graph components");
}

void testDisjointSet() {
    DisjointSet set(6);
    check(set.find(0) == 0, "disjoint set initial find");
    set.unionSet(0, 1);
    set.unionSet(1, 2);
    set.unionSet(3, 4);
    check(set.find(2) == set.find(0), "disjoint set union");
    check(set.find(3) != set.find(0), "disjoint set separate sets");
}
} // namespace

int main() {
    testHeaps();
    testAvlTree();
    testHashTable();
    testGraph();
    testDisjointSet();

    if (failures != 0) {
        std::cerr << failures << " correctness test(s) failed" << std::endl;
        return 1;
    }
    std::cout << "All correctness tests passed" << std::endl;
    return 0;
}
