/*
This program implements a library for executing various operations on different data structures:
- MinHeap
- MaxHeap
- AVL Tree
- Graph
- Hash Table

The main function initializes instances of these data structures and reads commands from a file
"sample_inputs/commands.txt" by default. Each command specifies an action to perform on a
specific data structure, along with optional parameters. The program can also be run with a
value type (`int`, `double`, or `string`), a commands file, and an output file as arguments.

Functions:
- `readValues`: Reads values of the selected type from a file.
- `executeCommand`: Executes a command on the specified data structures and writes the output.
- `runProgram`: Initializes data structures, reads commands, executes them, and writes results.
- `main`: Selects the value type and command and output files.

Data Structures:
- `MinHeap`: Implements a minimum heap.
- `MaxHeap`: Implements a maximum heap.
- `AVLTree`: Implements an AVL tree.
- `Graph`: Implements a graph with integer vertex indices and numeric edge weights.
- `HashTable`: Implements a hash table.

Command Syntax:
Each command consists of an action followed by parameters.
Actions:
- BUILD: Builds a data structure from a file.
- GETSIZE: Retrieves the size of a data structure.
- FINDMIN: Finds the minimum element in a data structure.
- FINDMAX: Finds the maximum element in a data structure.
- SEARCH: Searches for an element in a data structure.
- DELETE: Deletes an element from a data structure.
- DELETEMIN: Deletes the minimum element from a min heap.
- DELETEMAX: Deletes the maximum element from a max heap.
- INSERT: Inserts an element into a data structure.
- COMPUTESHORTESTPATH: Computes the shortest path in a graph using Dijkstra's algorithm.
- COMPUTESPANNINGTREE: Computes the minimum spanning tree of a graph using Kruskal's algorithm.
- FINDCONNECTEDCOMPONENTS: Finds the number of connected components in a graph using the DFS algorithm.

Parameters:
- MINHEAP, MAXHEAP, AVLTREE, HASHTABLE, GRAPH: Specifies the data structure.
- Filename: Specifies the file from which to read data for building a data structure.
- Values and vertex indices: Additional parameters required by commands.

Values for heaps, trees, and hash tables use the selected type. Graph vertices remain integers;
edge weights use `double` in double mode and `int` in int or string mode. Input file paths are
resolved relative to the commands file.

Output:
- The program writes the output of each command and execution time to the selected output file,
  which defaults to "output.txt".
*/

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AVLTree.h"
#include "Graph.h"
#include "HashTable.h"
#include "MaxHeap.h"
#include "MinHeap.h"

std::string resolveInputPath(const std::string& commandsPath, const std::string& filename) {
    if (filename.empty() || filename[0] == '/' || filename[0] == '\\' ||
        (filename.size() > 1 && filename[1] == ':')) {
        return filename;
    }

    const std::string::size_type separator = commandsPath.find_last_of("/\\");
    if (separator == std::string::npos) {
        return filename;
    }
    return commandsPath.substr(0, separator + 1) + filename;
}

template <typename T>
bool readValues(const std::string& filename, std::vector<T>& values, std::ofstream& output) {
    std::ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        output << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    T value;
    while (inputFile >> value) {
        values.push_back(value);
    }
    if (!inputFile.eof()) {
        output << "Error: Could not parse file " << filename << std::endl;
        return false;
    }
    return true;
}

template <typename T, typename GraphWeight>
void executeCommand(const std::string& command, MinHeap<T>& minHeap, MaxHeap<T>& maxHeap,
                    AVLTree<T>& avlTree, Graph<GraphWeight>& graph, HashTable<T>& hashTable,
                    const std::string& commandsPath, std::ofstream& output) {
    std::istringstream input(command);
    std::string action;
    std::string structureType;
    input >> action;

    if (action == "BUILD") {
        std::string filename;
        input >> structureType >> filename;
        filename = resolveInputPath(commandsPath, filename);
        if (structureType == "GRAPH") {
            std::ifstream graphFile(filename);
            if (!graphFile.is_open()) {
                output << "Error: Could not open file " << filename << std::endl;
                return;
            }

            struct Edge {
                int source;
                int destination;
                GraphWeight weight;
            };
            std::vector<Edge> edges;
            int maxVertex = -1;
            int source;
            int destination;
            GraphWeight weight;
            while (graphFile >> source) {
                if (!(graphFile >> destination >> weight) || source < 0 || destination < 0) {
                    output << "Error: Invalid graph data in " << filename << std::endl;
                    return;
                }
                edges.push_back({source, destination, weight});
                maxVertex = std::max(maxVertex, std::max(source, destination));
            }
            if (!graphFile.eof()) {
                output << "Error: Could not parse graph file " << filename << std::endl;
                return;
            }

            graph = Graph<GraphWeight>(maxVertex + 1);
            for (const auto& edge : edges) {
                graph.addEdge(edge.source, edge.destination, edge.weight);
            }
            output << "Built Graph" << std::endl;
        } else {
            std::vector<T> elements;
            if (!readValues(filename, elements, output)) {
                return;
            }
            const T* data = elements.empty() ? nullptr : elements.data();
            int count = static_cast<int>(elements.size());

            if (structureType == "MINHEAP") {
                minHeap.buildHeap(data, count, MinHeap<T>::compare);
                output << "Built MinHeap" << std::endl;
            } else if (structureType == "MAXHEAP") {
                maxHeap.buildHeap(data, count, MaxHeap<T>::compare);
                output << "Built MaxHeap" << std::endl;
            } else if (structureType == "AVLTREE") {
                avlTree.buildTree(data, count);
                output << "Built AVL Tree" << std::endl;
            } else if (structureType == "HASHTABLE") {
                hashTable.buildTable(data, count);
                output << "Built Hash Table" << std::endl;
            }
        }
    } else if (action == "GETSIZE") {
        input >> structureType;
        if (structureType == "MINHEAP") {
            output << "Size of MinHeap: " << minHeap.getSize() << std::endl;
        } else if (structureType == "MAXHEAP") {
            output << "Size of MaxHeap: " << maxHeap.getSize() << std::endl;
        } else if (structureType == "AVLTREE") {
            output << "Size of AVL Tree: " << avlTree.getSize() << std::endl;
        } else if (structureType == "HASHTABLE") {
            output << "Size of Hash Table: " << hashTable.getSize() << std::endl;
        } else if (structureType == "GRAPH") {
            const auto size = graph.getSize();
            output << "Vertices of Graph: " << size.first << ", Edges of Graph: "
                   << size.second << std::endl;
        }
    } else if (action == "FINDMIN") {
        input >> structureType;
        if (structureType == "MINHEAP") {
            output << "Minimum element in Min Heap: " << minHeap.findMin() << std::endl;
        } else if (structureType == "AVLTREE") {
            output << "Minimum element in AVL Tree: " << avlTree.findMin() << std::endl;
        }
    } else if (action == "FINDMAX") {
        input >> structureType;
        if (structureType == "MAXHEAP") {
            output << "Maximum element in Max Heap: " << maxHeap.findMax() << std::endl;
        }
    } else if (action == "SEARCH") {
        T value;
        input >> structureType >> value;
        if (structureType == "AVLTREE") {
            if (avlTree.search(value) == "SUCCESS") {
                output << "SUCCESS: Element " << value << " found in AVL Tree" << std::endl;
            } else {
                output << "FAILURE: Element " << value << " not found in AVL Tree" << std::endl;
            }
        } else if (structureType == "HASHTABLE") {
            if (hashTable.search(value) == "SUCCESS") {
                output << "SUCCESS: Element " << value << " found in Hash Table" << std::endl;
            } else {
                output << "FAILURE: Element " << value << " not found in Hash Table" << std::endl;
            }
        }
    } else if (action == "DELETE") {
        input >> structureType;
        if (structureType == "AVLTREE") {
            T value;
            input >> value;
            avlTree.deleteNode(value);
            output << "Deleted element " << value << " from AVL Tree" << std::endl;
        } else if (structureType == "GRAPH") {
            int source;
            int destination;
            input >> source >> destination;
            graph.deleteEdge(source, destination);
            output << "Deleted edge (" << source << ", " << destination << ") from Graph"
                   << std::endl;
        }
    } else if (action == "DELETEMIN") {
        input >> structureType;
        if (structureType == "MINHEAP") {
            output << "Deleted minimum element "
                   << minHeap.extract(MinHeap<T>::compare) << " from MinHeap" << std::endl;
        }
    } else if (action == "DELETEMAX") {
        input >> structureType;
        if (structureType == "MAXHEAP") {
            output << "Deleted maximum element "
                   << maxHeap.extract(MaxHeap<T>::compare) << " from MaxHeap" << std::endl;
        }
    } else if (action == "INSERT") {
        input >> structureType;
        if (structureType == "MINHEAP") {
            T value;
            input >> value;
            minHeap.insert(value, MinHeap<T>::compare);
            output << "Inserted " << value << " to MinHeap" << std::endl;
        } else if (structureType == "MAXHEAP") {
            T value;
            input >> value;
            maxHeap.insert(value, MaxHeap<T>::compare);
            output << "Inserted " << value << " to MaxHeap" << std::endl;
        } else if (structureType == "AVLTREE") {
            T value;
            input >> value;
            avlTree.insert(value);
            output << "Inserted " << value << " to AVL Tree" << std::endl;
        } else if (structureType == "HASHTABLE") {
            T value;
            input >> value;
            hashTable.insert(value);
            output << "Inserted " << value << " to Hash Table" << std::endl;
        } else if (structureType == "GRAPH") {
            int source;
            int destination;
            GraphWeight weight{};
            input >> source >> destination;
            if (input >> weight) {
                graph.insertEdge(source, destination, weight);
            } else {
                graph.insertEdge(source, destination, GraphWeight{});
            }
            output << "Inserted edge (" << source << ", " << destination << ") to Graph"
                   << std::endl;
        }
    } else if (action == "COMPUTESHORTESTPATH") {
        input >> structureType;
        int source;
        int destination;
        input >> source >> destination;
        GraphWeight cost = graph.computeShortestPath(source, destination);
        output << "Shortest path from " << source << " to " << destination << " costs "
               << cost << std::endl;
    } else if (action == "COMPUTESPANNINGTREE") {
        GraphWeight cost = graph.computeSpanningTree();
        output << "Spanning tree of Graph costs " << cost << std::endl;
    } else if (action == "FINDCONNECTEDCOMPONENTS") {
        output << "The number of connected components of Graph is "
               << graph.findConnectedComponents() << std::endl;
    }
}

template <typename T, typename GraphWeight>
int runProgram(const std::string& commandsPath, const std::string& outputPath) {
    MinHeap<T> minHeap;
    MaxHeap<T> maxHeap;
    AVLTree<T> avlTree;
    Graph<GraphWeight> graph(10);
    HashTable<T> hashTable(1000);

    std::ifstream commandsFile(commandsPath);
    if (!commandsFile.is_open()) {
        std::cerr << "Error: Could not open commands file " << commandsPath << std::endl;
        return 1;
    }

    std::ofstream outputFile(outputPath);
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not open output file " << outputPath << std::endl;
        return 1;
    }

    std::string command;
    while (std::getline(commandsFile, command)) {
        auto start = std::chrono::steady_clock::now();
        executeCommand(command, minHeap, maxHeap, avlTree, graph, hashTable, commandsPath,
                       outputFile);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double> duration = end - start;
        outputFile << std::fixed << std::setprecision(6) << duration.count() << " sec\n\n";
    }
    return 0;
}

int main(int argc, char* argv[]) {
    const std::string type = argc > 1 ? argv[1] : "int";
    const std::string commandsPath = argc > 2 ? argv[2] : "sample_inputs/commands.txt";
    const std::string outputPath = argc > 3 ? argv[3] : "output.txt";

    if (argc > 4) {
        std::cerr << "Usage: " << argv[0] << " [int|double|string] [commands-file] [output-file]\n";
        return 1;
    }
    if (type == "int") {
        return runProgram<int, int>(commandsPath, outputPath);
    }
    if (type == "double") {
        return runProgram<double, double>(commandsPath, outputPath);
    }
    if (type == "string") {
        return runProgram<std::string, int>(commandsPath, outputPath);
    }

    std::cerr << "Error: Type must be int, double, or string\n";
    return 1;
}
