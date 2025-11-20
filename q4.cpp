#include <iostream>
#include <climits>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int v) {
        data = v;
        left = right = NULL;
    }
};
class BSTChecker {
public:
    bool isBSTUtil(Node* root, int minVal, int maxVal) {
        if(root == NULL) return true;
        if(root->data <= minVal || root->data >= maxVal)
            return false;

        return isBSTUtil(root->left, minVal, root->data) &&
               isBSTUtil(root->right, root->data, maxVal);
    }

    bool isBST(Node* root) {
        return isBSTUtil(root, INT_MIN, INT_MAX);
    }
};

int main() {
    Node* root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(20);
    root->left->right = new Node(7);

    BSTChecker checker;

    cout << (checker.isBST(root) ? "This is a BST" : "Not a BST");

    return 0;
}
