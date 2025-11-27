#include <iostream>
using namespace std;

const int ORDER = 3;

struct Node {
    int keys[ORDER - 1];
    Node* children[ORDER];
    bool isLeaf;
    int keyCount;
};

class BPlusTree {
public:
    Node* root;

    BPlusTree() {
        root = new Node();
        root->isLeaf = true;
        root->keyCount = 0;
    }

    void insert(int key) {
        if (root->keyCount == ORDER - 1) {
            Node* newRoot = new Node();
            newRoot->children[0] = root;
            splitChild(newRoot, 0);
            insertNonFull(newRoot, key);
            root = newRoot;
        } else {
            insertNonFull(root, key);
        }
    }

    void insertNonFull(Node* node, int key) {
        if (node->isLeaf) {
            int i = node->keyCount - 1;
            while (i >= 0 && key < node->keys[i]) {
                node->keys[i + 1] = node->keys[i];
                i--;
            }
            node->keys[i + 1] = key;
            node->keyCount++;
        } else {
            int i = 0;
            while (i < node->keyCount && key > node->keys[i]) i++;
            if (node->children[i]->keyCount == ORDER - 1) {
                splitChild(node, i);
                if (key > node->keys[i]) i++;
            }
            insertNonFull(node->children[i], key);
        }
    }

    void splitChild(Node* parent, int index) {
        Node* child = parent->children[index];
        Node* newChild = new Node();
        newChild->isLeaf = child->isLeaf;
        for (int i = 0; i < (ORDER - 1) / 2; i++) {
            newChild->keys[i] = child->keys[i + (ORDER + 1) / 2];
        }
        for (int i = parent->keyCount; i > index; i--) {
            parent->keys[i] = parent->keys[i - 1];
            parent->children[i + 1] = parent->children[i];
        }
        parent->keys[index] = child->keys[(ORDER - 1) / 2];
        parent->children[index + 1] = newChild;
        child->keyCount = (ORDER - 1) / 2;
        newChild->keyCount = (ORDER - 1) / 2;
        parent->keyCount++;
    }

    void printTree(Node* node, int level) {
        if (node != nullptr) {
            for (int i = 0; i < level; i++) cout << "  ";
            for (int i = 0; i < node->keyCount; i++) {
                cout << node->keys[i] <<  " ";
            }
            cout << endl;
            if (!node->isLeaf) {
                for (int i = 0; i <= node->keyCount; i++) {
                    printTree(node->children[i], level + 1);
                }
            }
        }
    }

    void printTree() {
        printTree(root, 0);
    }

    Node* search(int key) {
        return search(root, key);
    }

    Node* search(Node* node, int key) {
        if (node == nullptr) return nullptr;
        int i = 0;
        while (i < node->keyCount && key > node->keys[i]) i++;
        if (i < node->keyCount && key == node->keys[i]) return node;
        if (node->isLeaf) return nullptr;
        return search(node->children[i], key);
    }
};

int main() {
    BPlusTree tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    tree.insert(6);
    tree.insert(12);
    tree.insert(30);
    tree.printTree();
    int key = 12;
    Node* node = tree.search(key);
    if (node != nullptr) {
        cout << "Data ditemukan: " << key << endl;
    } else {
        cout << "Data tidak ditemukan: " << key << endl;
    }
    return 0;
}
