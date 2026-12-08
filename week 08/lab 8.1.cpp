#include <algorithm>
#include <iostream>
using namespace std;

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;

    Node(int value)
        : key(value), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* node) {
    return node == nullptr ? 0 : node->height;
}

int getBalance(Node* node) {
    return node == nullptr ? 0 : height(node->left) - height(node->right);
}

// LL case: rotate right
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* middle = x->right;

    x->right = y;
    y->left = middle;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

// RR case: rotate left
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* middle = y->left;

    y->left = x;
    x->right = middle;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

Node* insert(Node* node, int key) {
    // Insert as in a regular binary search tree.
    if (node == nullptr) {
        return new Node(key);
    }

    if (key < node->key) {
        node->left = insert(node->left, key);
    } else if (key > node->key) {
        node->right = insert(node->right, key);
    } else {
        return node; // Ignore duplicate keys.
    }

    // Update height and check balance.
    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    // LL: left subtree of the left child is too tall.
    if (balance > 1 && key < node->left->key) {
        return rotateRight(node);
    }

    // RR: right subtree of the right child is too tall.
    if (balance < -1 && key > node->right->key) {
        return rotateLeft(node);
    }

    // LR: right subtree of the left child is too tall.
    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // RL: left subtree of the right child is too tall.
    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void preorder(Node* root) {
    if (root == nullptr) return;

    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

void deleteTree(Node* root) {
    if (root == nullptr) return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int count, value;

    cout << "How many values do you want to insert? ";
    cin >> count;

    for (int i = 0; i < count; i++) {
        cout << "Enter value: ";
        cin >> value;
        root = insert(root, value);
    }

    cout << "Preorder traversal of the AVL tree: ";
    preorder(root);
    cout << '\n';

    deleteTree(root);
    return 0;
}
