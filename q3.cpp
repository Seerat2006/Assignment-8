#include <iostream>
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

class BST {
public:
    Node* insert(Node* root, int key) {
        if(root == NULL) return new Node(key);
        if(key < root->data) root->left = insert(root->left, key);
        else if(key > root->data) root->right = insert(root->right, key);
        return root;
    }
    Node* minNode(Node* root) {
        while(root->left != NULL)
            root = root->left;
        return root;
    }
    Node* deleteNode(Node* root, int key) {
        if(root == NULL) return NULL;

        if(key < root->data)
            root->left = deleteNode(root->left, key);
        else if(key > root->data)
            root->right = deleteNode(root->right, key);
        else {
            if(root->left == NULL) return root->right;
            else if(root->right == NULL) return root->left;

            Node* temp = minNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
        return root;
    }
    int maxDepth(Node* root) {
        if(root == NULL) return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
    int minDepth(Node* root) {
        if(root == NULL) return 0;
        if(root->left == NULL) return 1 + minDepth(root->right);
        if(root->right == NULL) return 1 + minDepth(root->left);
        return 1 + min(minDepth(root->left), minDepth(root->right));
    }
};

int main() {
    BST tree;
    Node* root = NULL;

    int arr[] = {50, 30, 20, 40, 70, 60, 80};
    for(int x : arr)
        root = tree.insert(root, x);

    root = tree.deleteNode(root, 20);

    cout << "Max Depth: " << tree.maxDepth(root) << endl;
    cout << "Min Depth: " << tree.minDepth(root) << endl;

    return 0;
}
