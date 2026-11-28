#pragma once
#include "../common/Models.h"

class AVL {
    struct Node {
        Parcel* parcel;
        Node* left;
        Node* right;
        int height;
    };
    Node* root;

    int nodeHeight(Node* node) {
        if (node == NULL) return 0;
        return node->height;
    }
    void updateHeight(Node* node) {
        int left = nodeHeight(node->left);
        int right = nodeHeight(node->right);
        if (left > right) node->height = left + 1;
        else node->height = right + 1;
    }
    int balance(Node* node) {
        return nodeHeight(node->left) - nodeHeight(node->right);
    }
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* middle = x->right;
        x->right = y;
        y->left = middle;
        updateHeight(y);
        updateHeight(x);
        return x;
    }
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* middle = y->left;
        y->left = x;
        x->right = middle;
        updateHeight(x);
        updateHeight(y);
        return y;
    }
    Node* insertNode(Node* node, Parcel* p) {
        if (node == NULL) {
            Node* fresh = new Node;
            fresh->parcel = p;
            fresh->left = fresh->right = NULL;
            fresh->height = 1;
            return fresh;
        }
        if (p->id < node->parcel->id)
            node->left = insertNode(node->left, p);
        else if (p->id > node->parcel->id)
            node->right = insertNode(node->right, p);
        else return node;

        updateHeight(node);
        int factor = balance(node);
        // LL and LR cases.
        if (factor > 1) {
            if (p->id > node->left->parcel->id)
                node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // RR and RL cases.
        if (factor < -1) {
            if (p->id < node->right->parcel->id)
                node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }
    void inorder(Node* node) {
        if (node == NULL) return;
        inorder(node->left);
        cout << node->parcel->id << ' ';
        inorder(node->right);
    }
    void clear(Node* node) {
        if (node == NULL) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    AVL() { root = NULL; }
    ~AVL() { clear(root); }
    void insert(Parcel* p) { root = insertNode(root, p); }
    int height() { return nodeHeight(root); }
    void display() { inorder(root); cout << '\n'; }
    Parcel* find(int id, int& comparisons) {
        comparisons = 0;
        Node* current = root;
        while (current != NULL) {
            comparisons++;
            if (id == current->parcel->id) return current->parcel;
            if (id < current->parcel->id) current = current->left;
            else current = current->right;
        }
        return NULL;
    }
};
