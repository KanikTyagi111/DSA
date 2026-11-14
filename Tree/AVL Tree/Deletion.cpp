#include<iostream>
using namespace std;

class Node {
    public:
    int data, height;
    Node *left, *right;

    Node(int val) {
        data = val;
        height = 1;
        left = right = NULL;
    }
};

int getHeight(Node* root) {
    if(!root)
    return 0;

    return root->height;
}

int getBalance(Node* root) {
    return getHeight(root->left)-getHeight(root->right);
}

Node* rightRotation(Node* root) {
    Node *child = root->left;
    Node *childRight = child->right;

    child->right = root;
    root->left = childRight;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    child->height = 1 + max(getHeight(child->left), getHeight(child->right));

    return child;
}



Node* leftRotation(Node* root) {
    Node* child = root->right;
    Node* childLeft = child->left;

    child->left = root;
    root->right = childLeft;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    child->height = 1 + max(getHeight(child->left), getHeight(child->right));

    return child;
}



Node* insert(Node* root, int key) {
    if(!root)
    return new Node(key);

    if(key < root->data) {
        root->left = insert(root->left, key);
    }
    else if(key > root->data) {
        root->right = insert(root->right, key);
    }
    else {
        return root;
    }

    // update height
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    // balancing check
    int balance = getBalance(root);

    // left left case
    if(balance > 1 && key < root->left->data) {
        return rightRotation(root); // top node
    }
    // right right case
    else if(balance < -1 && key > root->right->data) {
        return leftRotation(root); // top node
    }
    // left right case
    else if(balance > 1 && key > root->left->data) {
        root->left = leftRotation(root->left); // middle node
        return rightRotation(root); // top node
    }
    // right left case
    else if(balance < -1 && key < root->right->data) {
        root->right = rightRotation(root->right); // middle node
        return leftRotation(root); // top node
    }
    // no unbalancing
    else {
        return root;
    }
}

Node* deleteNode(Node* root, int key) {
    if (!root) return NULL;

    // 1. Standard BST Deletion
    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } 
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } 
    else {
        // Leaf node
        if (!root->left && !root->right) {
            delete root;
            return NULL;
        }
        // 1 child exists (right)
        else if (root->right && !root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        // 1 child exists (left)
        else if (root->left && !root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // Both children exist
        else {
            // Find greatest element in left subtree (in-order predecessor)
            Node* child = root->left;
            while (child->right) {
                child = child->right;
            }
            // Copy predecessor's value to current node
            root->data = child->data;
            // Recursively delete the predecessor so heights & balance update properly
            root->left = deleteNode(root->left, child->data);
        }
    }

    // 2. Update height (Now outside the if-else so all ancestors update)
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    // 3. Balancing check
    int balance = getBalance(root);

    // Left Heavy
    if (balance > 1) {
        // LL Case
        if (getBalance(root->left) >= 0) {
            return rightRotation(root);
        }
        // LR Case
        else {
            root->left = leftRotation(root->left);
            return rightRotation(root);
        }
    }
    // Right Heavy
    else if (balance < -1) {
        // RR Case (Fixed: leftRotation instead of rightRotation)
        if (getBalance(root->right) <= 0) {
            return leftRotation(root);
        }
        // RL Case
        else {
            root->right = rightRotation(root->right);
            return leftRotation(root);
        }
    }

    return root;
}


void inOrder(Node* root) {
    if(!root)
    return;

    inOrder(root->left);
    cout<<root->data<<" ";
    inOrder(root->right);
}

void preOrder(Node* root) {
    if(!root)
    return;
    
    cout<<root->data<<" ";
    preOrder(root->left);
    preOrder(root->right);
}

int main() {
    Node* root = NULL;

    root = insert(root, 10);
    root = insert(root, 50);
    root = insert(root, 90);
    root = insert(root, 37);
    root = insert(root, 93);
    root = insert(root, 67);
    root = insert(root, 33);
    root = insert(root, 56);

    root = deleteNode(root, 37);
    cout<<"InOrder : "<<endl;
    inOrder(root);
    
    
}