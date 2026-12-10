#ifndef HEAP_H
#define HEAP_H

#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "CustomAlgorithm.h"

template <typename T = int>
class Heap {
protected:
    std::vector<T> data;
    int size;
    virtual void reheapDown(int index, bool (*compare)(T, T)) = 0;
    virtual void reheapUp(int index, bool (*compare)(T, T)) = 0;

public:
    Heap() : size(0) {}
    virtual ~Heap() = default;
    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;

    void buildHeap(const T* elements, int count, bool (*compare)(T, T)) {
        if (count < 0) {
            throw std::invalid_argument("Heap size cannot be negative");
        }
        std::vector<T> newData;
        if (count > 0) {
            newData.assign(elements, elements + count);
        }
        data.swap(newData);
        size = count;

        for (int i = size / 2 - 1; i >= 0; --i) {
            reheapDown(i, compare);
        }
    }

    int getSize() const { return size; }

    virtual void insert(const T& element, bool (*compare)(T, T)) {
        data.push_back(element);
        ++size;
        reheapUp(size - 1, compare);
    }

    virtual T extract(bool (*compare)(T, T)) {
        if (size == 0) {
            throw std::runtime_error("Heap is empty");
        }
        T root = data[0];
        if (size > 1) {
            data[0] = data.back();
        }
        data.pop_back();
        --size;
        if (size > 0) {
            reheapDown(0, compare);
        }
        return root;
    }

    void printHeap(const std::string& heaptype, std::ofstream& output) const {
        output << heaptype;
        for (int i = 0; i < size; ++i) {
            output << data[i] << " ";
        }
        output << std::endl;
    }
};

#endif // HEAP_H
