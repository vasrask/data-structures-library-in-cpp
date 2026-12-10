#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "Heap.h"
#include <stdexcept>

template <typename T = int>
class MaxHeap : public Heap<T> {
protected:
    void reheapDown(int index, bool (*compare)(T, T)) override {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;
        if (left < this->size && compare(this->data[left], this->data[largest])) {
            largest = left;
        }
        if (right < this->size && compare(this->data[right], this->data[largest])) {
            largest = right;
        }
        if (largest != index) {
            CustomAlgorithm<T>::swap(this->data[index], this->data[largest]);
            reheapDown(largest, compare);
        }
    }

    void reheapUp(int index, bool (*compare)(T, T)) override {
        int parent = (index - 1) / 2;
        if (index && compare(this->data[index], this->data[parent])) {
            CustomAlgorithm<T>::swap(this->data[index], this->data[parent]);
            reheapUp(parent, compare);
        }
    }

public:
    static bool compare(T a, T b) { return a > b; }

    const T& findMax() const {
        if (this->size == 0) {
            throw std::runtime_error("Heap is empty");
        }
        return this->data[0];
    }
};

#endif // MAXHEAP_H
