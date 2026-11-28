#pragma once
#include "../common/Models.h"

class BST {
    struct Node {
        Parcel* parcel;
        Node* left;
        Node* right;
    };
    Node* root;

    Node* insertNode(Node* node, Parcel* p) {
        if (node == NULL) {
            Node* fresh = new Node;
            fresh->parcel = p;
            fresh->left = fresh->right = NULL;
            return fresh;
        }
        if (p->id < node->parcel->id)
            node->left = insertNode(node->left, p);
        else if (p->id > node->parcel->id)
            node->right = insertNode(node->right, p);
        return node;
    }
    int nodeHeight(Node* node) {
        if (node == NULL) return 0;
        int left = nodeHeight(node->left);
        int right = nodeHeight(node->right);
        if (left > right) return left + 1;
        return right + 1;
    }
    void inorder(Node* node) {
        if (node == NULL) return;
        inorder(node->left);
        printParcel(node->parcel);
        inorder(node->right);
    }
    void clear(Node* node) {
        if (node == NULL) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() { root = NULL; }
    ~BST() { clear(root); }
    void insert(Parcel* p) { root = insertNode(root, p); }
    int height() { return nodeHeight(root); }
    void display() { inorder(root); }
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
