#include <algorithm>
#include <iostream>
#include <queue>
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

Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* middle = x->right;

    x->right = y;
    y->left = middle;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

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

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key) {
        return rotateRight(node); // LL
    }

    if (balance < -1 && key > node->right->key) {
        return rotateLeft(node); // RR
    }

    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left); // LR, first rotation
        return rotateRight(node);            // LR, second rotation
    }

    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right); // RL, first rotation
        return rotateLeft(node);                // RL, second rotation
    }

    return node;
}

void levelOrder(Node* root) {
    if (root == nullptr) {
        cout << "The tree is empty.\n";
        return;
    }

    queue<Node*> nodes;
    nodes.push(root);

    while (!nodes.empty()) {
        Node* current = nodes.front();
        nodes.pop();

        cout << current->key << " ";

        if (current->left != nullptr) {
            nodes.push(current->left);
        }
        if (current->right != nullptr) {
            nodes.push(current->right);
        }
    }

    cout << '\n';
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

    cout << "Level order traversal: ";
    levelOrder(root);

    deleteTree(root);
    return 0;
}
