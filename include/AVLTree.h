#ifndef AVLTREE_H
#define AVLTREE_H

#include <algorithm>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

template <typename T>
struct AVLNode {
    T key;
    int height;
    std::unique_ptr<AVLNode<T>> left;
    std::unique_ptr<AVLNode<T>> right;
    explicit AVLNode(const T& value) : key(value), height(1) {}
};

template <typename T = int>
class AVLTree {
private:
    std::unique_ptr<AVLNode<T>> root;

    static int height(const AVLNode<T>* node) {
        return node ? node->height : 0;
    }

    static int getBalance(const AVLNode<T>* node) {
        return node ? height(node->left.get()) - height(node->right.get()) : 0;
    }

    static std::unique_ptr<AVLNode<T>> rotateRight(std::unique_ptr<AVLNode<T>> y) {
        std::unique_ptr<AVLNode<T>> x = std::move(y->left);
        y->left = std::move(x->right);
        y->height = 1 + std::max(height(y->left.get()), height(y->right.get()));
        x->right = std::move(y);
        x->height = 1 + std::max(height(x->left.get()), height(x->right.get()));
        return x;
    }

    static std::unique_ptr<AVLNode<T>> rotateLeft(std::unique_ptr<AVLNode<T>> x) {
        std::unique_ptr<AVLNode<T>> y = std::move(x->right);
        x->right = std::move(y->left);
        x->height = 1 + std::max(height(x->left.get()), height(x->right.get()));
        y->left = std::move(x);
        y->height = 1 + std::max(height(y->left.get()), height(y->right.get()));
        return y;
    }

    static void insert(std::unique_ptr<AVLNode<T>>& node, const T& key) {
        if (!node) {
            node.reset(new AVLNode<T>(key));
            return;
        }
        if (key < node->key) {
            insert(node->left, key);
        } else if (node->key < key) {
            insert(node->right, key);
        } else {
            return;
        }

        node->height = 1 + std::max(height(node->left.get()), height(node->right.get()));
        int balance = getBalance(node.get());
        if (balance > 1 && key < node->left->key) {
            node = rotateRight(std::move(node));
        } else if (balance < -1 && node->right->key < key) {
            node = rotateLeft(std::move(node));
        } else if (balance > 1 && node->left->key < key) {
            node->left = rotateLeft(std::move(node->left));
            node = rotateRight(std::move(node));
        } else if (balance < -1 && key < node->right->key) {
            node->right = rotateRight(std::move(node->right));
            node = rotateLeft(std::move(node));
        }
    }

    static const AVLNode<T>* findMinNode(const AVLNode<T>* node) {
        while (node && node->left) {
            node = node->left.get();
        }
        return node;
    }

    static void deleteNode(std::unique_ptr<AVLNode<T>>& node, const T& key) {
        if (!node) {
            return;
        }
        if (key < node->key) {
            deleteNode(node->left, key);
        } else if (node->key < key) {
            deleteNode(node->right, key);
        } else {
            if (!node->left) {
                node = std::move(node->right);
            } else if (!node->right) {
                node = std::move(node->left);
            } else {
                const T successorKey = findMinNode(node->right.get())->key;
                node->key = successorKey;
                deleteNode(node->right, successorKey);
            }
        }

        if (!node) {
            return;
        }
        node->height = 1 + std::max(height(node->left.get()), height(node->right.get()));
        int balance = getBalance(node.get());
        if (balance > 1 && getBalance(node->left.get()) >= 0) {
            node = rotateRight(std::move(node));
        } else if (balance > 1 && getBalance(node->left.get()) < 0) {
            node->left = rotateLeft(std::move(node->left));
            node = rotateRight(std::move(node));
        } else if (balance < -1 && getBalance(node->right.get()) <= 0) {
            node = rotateLeft(std::move(node));
        } else if (balance < -1 && getBalance(node->right.get()) > 0) {
            node->right = rotateRight(std::move(node->right));
            node = rotateLeft(std::move(node));
        }
    }

    static const AVLNode<T>* searchNode(const AVLNode<T>* node, const T& key) {
        while (node && (node->key < key || key < node->key)) {
            node = key < node->key ? node->left.get() : node->right.get();
        }
        return node;
    }

    static int size(const AVLNode<T>* node) {
        return node ? 1 + size(node->left.get()) + size(node->right.get()) : 0;
    }

    static void printNode(const AVLNode<T>* node, std::ofstream& output) {
        if (node) {
            printNode(node->left.get(), output);
            output << node->key << " ";
            printNode(node->right.get(), output);
        }
    }

public:
    AVLTree() = default;
    AVLTree(AVLTree&&) = default;
    AVLTree& operator=(AVLTree&&) = default;
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(const T& key) { insert(root, key); }

    void buildTree(const T* elements, int count) {
        if (count < 0) {
            throw std::invalid_argument("AVL tree size cannot be negative");
        }
        root.reset();
        for (int i = 0; i < count; ++i) {
            insert(elements[i]);
        }
    }

    int getSize() const { return size(root.get()); }

    T findMin() const {
        const AVLNode<T>* minNode = findMinNode(root.get());
        if (!minNode) {
            throw std::runtime_error("AVL tree is empty");
        }
        return minNode->key;
    }

    std::string search(const T& key) const {
        return searchNode(root.get(), key) ? "SUCCESS" : "FAILURE";
    }

    void deleteNode(const T& key) { deleteNode(root, key); }

    void printAVLTree(std::ofstream& output) const {
        output << "AVL Tree: ";
        printNode(root, output);
        output << std::endl;
    }
};

#endif // AVLTREE_H
