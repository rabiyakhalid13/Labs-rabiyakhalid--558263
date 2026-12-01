#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int data, height;       // a leaf has height 0
    Node *left, *right;
};

// Helpers (empty tree has height -1)
int height(Node* n) { return n ? n->height : -1; }
int balance(Node* n) { return height(n->left) - height(n->right); }
void update(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

// Rotations
Node* rotateRight(Node* k) {            // fixes LL
    Node* c = k->left;
    k->left = c->right;
    c->right = k;
    update(k);                          // k is now below c, so update it first
    update(c);
    return c;                           // new root of this subtree
}

Node* rotateLeft(Node* k) {             // fixes RR
    Node* c = k->right;
    k->right = c->left;
    c->left = k;
    update(k);
    update(c);
    return c;
}

// Rebalance: used after both insert and delete
// Rotates only when the balance factor is +2 or -2
Node* rebalance(Node* n) {
    update(n);
    int bf = balance(n);

    if (bf > 1) {                                           // left too heavy
        if (balance(n->left) < 0)
            n->left = rotateLeft(n->left);                  // LR: fix child first
        return rotateRight(n);                              // LL
    }
    if (bf < -1) {                                          // right too heavy
        if (balance(n->right) > 0)
            n->right = rotateRight(n->right);               // RL: fix child first
        return rotateLeft(n);                               // RR
    }
    return n;                                               // already balanced
}

Node* insert(Node* n, int key) {
    if (n == NULL) return new Node{key, 0, NULL, NULL};
    if (key < n->data)      n->left = insert(n->left, key);
    else if (key > n->data) n->right = insert(n->right, key);
    else return n;                                          // duplicate, ignore
    return rebalance(n);
}

Node* deleteNode(Node* n, int key) {
    if (n == NULL) return NULL;
    if (key < n->data)      n->left = deleteNode(n->left, key);
    else if (key > n->data) n->right = deleteNode(n->right, key);
    else {
        // 0 or 1 child: replace the node with its child
        if (n->left == NULL || n->right == NULL) {
            Node* child = n->left ? n->left : n->right;
            delete n;
            return child;
        }
        // 2 children: copy the smallest value of the right subtree, then delete it
        Node* s = n->right;
        while (s->left) s = s->left;
        n->data = s->data;
        n->right = deleteNode(n->right, s->data);
    }
    return rebalance(n);
}

// Collect k values: the largest ones (reverse inorder) or the smallest (inorder)
void collect(Node* n, int k, bool largest, vector<int>& out) {
    if (n == NULL || (int)out.size() >= k) return;
    collect(largest ? n->right : n->left, k, largest, out);
    if ((int)out.size() < k) out.push_back(n->data);
    collect(largest ? n->left : n->right, k, largest, out);
}

// Prints the tree sideways (root on the left, right subtree on top)
void printTree(Node* n, int depth) {
    if (n == NULL) return;
    printTree(n->right, depth + 1);
    for (int i = 0; i < depth; i++) cout << "      ";
    cout << n->data << " [bf=" << balance(n) << "]\n";
    printTree(n->left, depth + 1);
}

int main() {
    Node* root = NULL;
    int count, x, criterion, k;

    // 1. Insert multiple elements, print the tree after each insertion
    cout << "How many elements to insert? ";
    cin >> count;
    for (int i = 0; i < count; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> x;
        root = insert(root, x);
        cout << "Tree after inserting " << x << ":\n";
        printTree(root, 0);
        cout << "----------\n";
    }

    // 2. Query top k
    cout << "Criterion (1 = max, 2 = min, 3 = sum of k largest): ";
    cin >> criterion;
    cout << "Enter k: ";
    cin >> k;

    vector<int> top;
    collect(root, k, criterion != 2, top);

    int sum = 0;
    cout << "Top " << top.size() << " elements:";
    for (int v : top) {
        cout << " " << v;
        sum += v;
    }
    cout << "\n";
    if (criterion == 3) cout << "Sum = " << sum << "\n";

    // 3. Delete the top k, print the tree after each deletion
    for (int v : top) {
        root = deleteNode(root, v);
        cout << "Tree after deleting " << v << ":\n";
        if (root == NULL) cout << "(tree is empty)\n";
        printTree(root, 0);
        cout << "----------\n";
    }

    return 0;
}