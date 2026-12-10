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

## CMake build
The data structures are provided by the header-only `data_structures` library target. CMake also builds the command-line application and defines tests for the int, string, and double modes.

From the repository root:

```bash
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build --output-on-failure -C Release
```

Run the application from the repository root so its sample command and input files are available:

```bash
./build/data_structures_app
./build/data_structures_app string sample_inputs/commands_string.txt output-string.txt
./build/data_structures_app double sample_inputs/commands_double.txt output-double.txt
```

On Windows with MinGW, use a fresh build directory and select its generator explicitly:

```powershell
cmake -G "MinGW Makefiles" -S . -B build-mingw
cmake --build build-mingw --config Release
ctest --test-dir build-mingw --output-on-failure -C Release
```

## Generic types
The heaps, AVL tree, and hash table are class templates and use `int` by default. They can be instantiated with other types, for example `MinHeap<std::string>`, `AVLTree<std::string>`, or `HashTable<std::string>`. Heap and tree values must support comparison; values printed to a stream must also support `operator<<`. Hash tables use `std::hash` by default and accept custom hash/equality types as template parameters.

`Graph<Weight>` keeps vertices as integer indices and allows a numeric weight type such as `double` in `double` mode; its shortest-path and spanning-tree algorithms require weights to support arithmetic and ordering. Dijkstra's algorithm assumes non-negative edge weights. `Graph<>` uses `int` weights by default.

Template implementations are defined in the headers. Queries for the minimum or maximum of an empty heap, or the minimum of an empty tree, throw `std::runtime_error`.


## Author
Vasiliki Raskopoulou

---
This project was created as part of a data structures and algorithms course assignment.