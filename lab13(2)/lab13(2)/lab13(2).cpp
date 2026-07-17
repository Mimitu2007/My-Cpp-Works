#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left, * right;
};

Node* createNode(int x) {
    Node* newNode = new Node;
    newNode->data = x;
    newNode->left = newNode->right = nullptr;
    return newNode;
}

Node* insert(Node* root, int x) {
    if (root == nullptr) return createNode(x);
    if (x < root->data) root->left = insert(root->left, x);
    else if (x > root->data) root->right = insert(root->right, x);
    return root;
}

void inorder(Node* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

void findMinLeaf(Node* root, int& minVal) {
    if (root == nullptr) return;
    if (root->left == nullptr && root->right == nullptr) {
        if (root->data < minVal) minVal = root->data;
        return;
    }
    findMinLeaf(root->left, minVal);
    findMinLeaf(root->right, minVal);
}

int main() {
    Node* root = nullptr;
    int values[] = { 50, 30, 70, 20, 40, 60, 80, 15, 25, 35, 45, 55, 65, 75, 85,
                    10, 18, 22, 28, 33, 38, 42, 48, 52, 58, 62, 68, 72, 78, 82, 90 };

    for (int v : values) root = insert(root, v);

    cout << "Symmetric (Inorder) Traversal: " << endl;
    inorder(root);
    cout << endl;

    int minLeafValue = 2147483647;
    findMinLeaf(root, minLeafValue);
    cout << "Minimum leaf value: " << minLeafValue << endl;

    return 0;
}