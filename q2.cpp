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
        if(key < root->data)
            root->left = insert(root->left, key);
        else if(key > root->data)
            root->right = insert(root->right, key);
        return root;
    }
    Node* searchRec(Node* root, int key) {
        if(root == NULL || root->data == key) return root;
        if(key < root->data) return searchRec(root->left, key);
        return searchRec(root->right, key);
    }
    Node* searchIter(Node* root, int key) {
        while(root != NULL) {
            if(key == root->data) return root;
            else if(key < root->data) root = root->left;
            else root = root->right;
        }
        return NULL;
    }
    Node* minimum(Node* root) {
        while(root->left != NULL)
            root = root->left;
        return root;
    }
    Node* maximum(Node* root) {
        while(root->right != NULL)
            root = root->right;
        return root;
    }
    Node* inorderSuccessor(Node* root, Node* target) {
        Node* succ = NULL;
        while(root != NULL) {
            if(target->data < root->data) {
                succ = root;
                root = root->left;
            } else {
                root = root->right;
            }
        }
        return succ;
    }
    Node* inorderPredecessor(Node* root, Node* target) {
        Node* pred = NULL;
        while(root != NULL) {
            if(target->data > root->data) {
                pred = root;
                root = root->right;
            } else {
                root = root->left;
            }
        }
        return pred;
    }
};

int main() {
    BST tree;
    Node* root = NULL;

    int arr[] = {50, 30, 20, 40, 70, 60, 80};
    for(int x : arr)
        root = tree.insert(root, x);

    Node* target = tree.searchRec(root, 60);

    cout << "Minimum: " << tree.minimum(root)->data << endl;
    cout << "Maximum: " << tree.maximum(root)->data << endl;
    cout << "Search Recursive (40): " << (tree.searchRec(root, 40) ? "Found" : "Not Found") << endl;
    cout << "Search Iterative (90): " << (tree.searchIter(root, 90) ? "Found" : "Not Found") << endl;

    cout << "Inorder Successor of 60: " << tree.inorderSuccessor(root, target)->data << endl;
    cout << "Inorder Predecessor of 60: " << tree.inorderPredecessor(root, target)->data << endl;

    return 0;
}
