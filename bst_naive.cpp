#include <iostream>

// Node structure for the binary search tree
struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

/**
 * Binary Search Tree class with naive implementation.
 * 
 * Time Complexity Analysis:
 * - Best case: O(1) - when inserting/deleting at root or immediate child (balanced tree, lucky path)
 * - Worst case: O(n) - when tree degenerates to a linked list (sorted input)
 * - Average case: O(log n) - assuming random insertion order maintaining approximate balance
 * 
 * All operations follow the BST property: left subtree keys < node key < right subtree keys.
 * No balancing (AVL/Red-Black), hence "naive" version. Duplicates not allowed.
 */
class BST {
private:
    Node* root;

    // Helper to insert a new key recursively
    Node* insertRec(Node* node, int key) {
        if (node == nullptr) {
            return new Node(key);  // O(1) base case
        }
        if (key < node->key) {
            node->left = insertRec(node->left, key);  // Traverse left: height levels
        } else if (key > node->key) {
            node->right = insertRec(node->right, key);  // Traverse right: height levels
        }
        // Duplicate ignored
        return node;
    }

    // Helper to find minimum value node (leftmost)
    Node* minValueNode(Node* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;  // O(h) where h is height
    }

    // Helper to delete a key recursively
    Node* deleteRec(Node* node, int key) {
        if (node == nullptr) return node;  // Not found: O(1)

        if (key < node->key) {
            node->left = deleteRec(node->left, key);
        } else if (key > node->key) {
            node->right = deleteRec(node->right, key);
        } else {
            // Node found: handle 0/1/2 children
            if (node->left == nullptr) {  // 0 or 1 child (right)
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {  // 1 child (left)
                Node* temp = node->left;
                delete node;
                return temp;
            }
            // 2 children: replace with inorder successor (min in right subtree)
            Node* temp = minValueNode(node->right);
            node->key = temp->key;  // Copy successor key
            node->right = deleteRec(node->right, temp->key);  // Delete successor
        }
        return node;
    }

public:
    BST() : root(nullptr) {}

    // Public insert: O(1) to O(n) depending on tree shape
    void insert(int key) {
        root = insertRec(root, key);
    }

    // Public delete: O(1) to O(n) depending on tree shape
    void remove(int key) {
        root = deleteRec(root, key);
    }

    // Helper for inorder traversal (sorted order verification)
    void inorder(Node* node) {
        if (node != nullptr) {
            inorder(node->left);
            std::cout << node->key << " ";
            inorder(node->right);
        }
    }

    void printInorder() {
        inorder(root);
        std::cout << std::endl;
    }
};

// Example usage
int main() {
    BST tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(20);
    tree.insert(40);
    tree.insert(70);
    tree.insert(60);
    tree.insert(80);

    std::cout << "Inorder traversal: ";
    tree.printInorder();  // Expected: 20 30 40 50 60 70 80

    tree.remove(30);
    std::cout << "After removing 30: ";
    tree.printInorder();  // Expected: 20 40 50 60 70 80

    return 0;
}