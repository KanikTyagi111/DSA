#include <iostream>
#include <vector>
using namespace std;

class Node {
public:
    int data;
    Node *left, *right;
    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

vector<int> inorder(Node *root) {
    vector<int> ans;
    while (root) {
        if (!root->left) { // Left child doesn't exist
            ans.push_back(root->data);
            root = root->right;
        } else { // Left child exists
            Node *curr = root->left;
            while (curr->right && curr->right != root) {
                curr = curr->right;
            }
            
            if (curr->right == NULL) { // Not traversed
                curr->right = root;
                root = root->left;
            } else { // Traversed
                curr->right = NULL;
                ans.push_back(root->data);
                root = root->right;
            }
        }
    }
    return ans;
}

int main() {
    // Sample Binary Tree:
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    vector<int> result = inorder(root);

    cout << "Inorder Traversal: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}
