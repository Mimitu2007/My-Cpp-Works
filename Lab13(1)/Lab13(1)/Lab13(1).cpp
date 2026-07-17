#include <iostream>
#include <string>

using namespace std;

struct ExpNode {
    string data;
    ExpNode* left, * right; 
};

ExpNode* createExpNode(string val) {
    ExpNode* newNode = new ExpNode;
    newNode->data = val;
    newNode->left = newNode->right = nullptr;
    return newNode;
}

void preorder(ExpNode* root) {
    if (root) {
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(ExpNode* root) {
    if (root) {
        if (root->left) cout << "(";
        inorder(root->left);
        cout << root->data;
        inorder(root->right);
        if (root->right) cout << ")";
    }
}

void postorder(ExpNode* root) {
    if (root) {
        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }
}

int main() {

    ExpNode* root = createExpNode("/");

    root->left = createExpNode("+");
    root->left->left = createExpNode("T");
    root->left->right = createExpNode("*");
    root->left->right->left = createExpNode("S");
    root->left->right->right = createExpNode("R");

    root->right = createExpNode("+");
    root->right->left = createExpNode("*");
    root->right->left->left = createExpNode("Z");
    root->right->left->right = createExpNode("X");
    root->right->right = createExpNode("/");
    root->right->right->left = createExpNode("Y");
    root->right->right->right = createExpNode("Q");

    cout << "Prefix notation: "; preorder(root); cout << endl;
    cout << "Infix notation: "; inorder(root); cout << endl;
    cout << "Postfix notation: "; postorder(root); cout << endl;

    return 0;
}