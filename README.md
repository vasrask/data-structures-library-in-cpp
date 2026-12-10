# Data Structures Library in C++
This project implements a library of fundamental data structures and algorithms in C++ and provides a command-driven interface to interact with them.

##  Overview
The program supports the following data structures:
- **MinHeap**
- **MaxHeap**
- **AVL Tree**
- **Graph**
- **Hash Table**

It reads a sequence of commands from `sample_inputs/commands.txt` by default, executes them on the corresponding data structures, and writes results (along with execution times) to `output.txt`.

Modify the command file and its input text files in `sample_inputs/` to change the operations and data.

## Build and run
On Linux:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp -o data-structures-library
./data-structures-library
```

The optional arguments select the value type, command file, and output file. With no arguments the program uses `int`, `sample_inputs/commands.txt`, and `output.txt`. From the repository root, the default int command set runs with `./data-structures-library`. To run the other types:

```bash
./data-structures-library string sample_inputs/commands_string.txt output-string.txt
./data-structures-library double sample_inputs/commands_double.txt output-double.txt
```

On Windows:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude main.cpp src\*.cpp -o data-structures-library.exe
.\data-structures-library.exe
```

## Generic types
The heaps, AVL tree, and hash table are class templates and use `int` by default. They can be instantiated with other types, for example `MinHeap<std::string>`, `AVLTree<std::string>`, or `HashTable<std::string>`. Heap and tree values must support comparison; values printed to a stream must also support `operator<<`. Hash tables use `std::hash` by default and accept custom hash/equality types as template parameters.

`Graph<Weight>` keeps vertices as integer indices and allows a numeric weight type such as `double` in `double` mode; its shortest-path and spanning-tree algorithms require weights to support arithmetic and ordering. Dijkstra's algorithm assumes non-negative edge weights. `Graph<>` uses `int` weights by default.

Template implementations are defined in the headers. Queries for the minimum or maximum of an empty heap, or the minimum of an empty tree, throw `std::runtime_error`.


## Author
Vasiliki Raskopoulou

---
This project was created as part of a data structures and algorithms course assignment.