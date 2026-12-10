#ifndef AVLTREE_H
#define AVLTREE_H

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <string>

template <typename T>
struct AVLNode {
    T key;
    int height;
    AVLNode* left;
    AVLNode* right;
    explicit AVLNode(const T& value) : key(value), height(1), left(nullptr), right(nullptr) {}
};

template <typename T = int>
class AVLTree {
private:
    AVLNode<T>* root;

    static int height(const AVLNode<T>* node) { return node ? node->height : 0; }
    static int getBalance(const AVLNode<T>* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }

    static AVLNode<T>* rotateRight(AVLNode<T>* y) {
        AVLNode<T>* x = y->left;
        AVLNode<T>* subtree = x->right;
        x->right = y;
        y->left = subtree;
        y->height = 1 + std::max(height(y->left), height(y->right));
        x->height = 1 + std::max(height(x->left), height(x->right));
        return x;
    }

    static AVLNode<T>* rotateLeft(AVLNode<T>* x) {
        AVLNode<T>* y = x->right;
        AVLNode<T>* subtree = y->left;
        y->left = x;
        x->right = subtree;
        x->height = 1 + std::max(height(x->left), height(x->right));
        y->height = 1 + std::max(height(y->left), height(y->right));
        return y;
    }

    static AVLNode<T>* insert(AVLNode<T>* node, const T& key) {
        if (!node) {
            return new AVLNode<T>(key);
        }
        if (key < node->key) {
            node->left = insert(node->left, key);
        } else if (node->key < key) {
            node->right = insert(node->right, key);
        } else {
            return node;
        }

        node->height = 1 + std::max(height(node->left), height(node->right));
        int balance = getBalance(node);
        if (balance > 1 && key < node->left->key) {
            return rotateRight(node);
        }
        if (balance < -1 && node->right->key < key) {
            return rotateLeft(node);
        }
        if (balance > 1 && node->left->key < key) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && key < node->right->key) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    static AVLNode<T>* findMinNode(AVLNode<T>* node) {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    static AVLNode<T>* deleteNode(AVLNode<T>* node, const T& key) {
        if (!node) {
            return nullptr;
        }
        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        } else if (node->key < key) {
            node->right = deleteNode(node->right, key);
        } else {
            if (!node->left || !node->right) {
                AVLNode<T>* child = node->left ? node->left : node->right;
                delete node;
                return child;
            }
            AVLNode<T>* successor = findMinNode(node->right);
            node->key = successor->key;
            node->right = deleteNode(node->right, successor->key);
        }

        node->height = 1 + std::max(height(node->left), height(node->right));
        int balance = getBalance(node);
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rotateRight(node);
        }
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && getBalance(node->right) <= 0) {
            return rotateLeft(node);
        }
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    static const AVLNode<T>* searchNode(const AVLNode<T>* node, const T& key) {
        while (node && (node->key < key || key < node->key)) {
            node = key < node->key ? node->left : node->right;
        }
        return node;
    }

    static int size(const AVLNode<T>* node) {
        return node ? 1 + size(node->left) + size(node->right) : 0;
    }

    static void printNode(const AVLNode<T>* node, std::ofstream& output) {
        if (node) {
            printNode(node->left, output);
            output << node->key << " ";
            printNode(node->right, output);
        }
    }

    static void destroy(AVLNode<T>* node) {
        if (node) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(const T& key) { root = insert(root, key); }

    void buildTree(const T* elements, int count) {
        for (int i = 0; i < count; ++i) {
            insert(elements[i]);
        }
    }

    int getSize() const { return size(root); }

    T findMin() const {
        const AVLNode<T>* minNode = findMinNode(root);
        if (!minNode) {
            throw std::runtime_error("AVL tree is empty");
        }
        return minNode->key;
    }

    std::string search(const T& key) const {
        return searchNode(root, key) ? "SUCCESS" : "FAILURE";
    }

    void deleteNode(const T& key) { root = deleteNode(root, key); }

    void printAVLTree(std::ofstream& output) const {
        output << "AVL Tree: ";
        printNode(root, output);
        output << std::endl;
    }
};

#endif // AVLTREE_H
