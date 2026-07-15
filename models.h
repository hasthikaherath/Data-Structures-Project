#ifndef MODELS_H
#define MODELS_H

#include <string>

using namespace std;

// =============================================================================
// NODE
// =============================================================================
struct Node {
    int id;
    string name;
    int qty;
    float price;
    string category;

    Node* next;
    Node* prev;

    Node(int i, string n, int q, float p, string c) {
        id = i;
        name = n;
        qty = q;
        price = p;
        category = c;

        next = NULL;
        prev = NULL;
    }
};

// =============================================================================
// BST NODE
// =============================================================================
struct BSTNode {
    int itemID;
    string name;

    BSTNode* left;
    BSTNode* right;

    BSTNode(int id, string n) {
        itemID = id;
        name = n;

        left = NULL;
        right = NULL;
    }
};

// =============================================================================
// OPERATION (For Undo Stack)
// =============================================================================
struct Operation {
    string type; // "ADD", "DELETE", "UPDATE_QTY", "UPDATE_PRICE", "RESTOCK"
    
    // Node data for restoring deleted items
    int id;
    string name;
    int qty;
    float price;
    string category;
    
    // Previous state data for reverting updates
    int prevQty;
    float prevPrice;

    Operation(string t, int i, string n, int q, float p, string c, int pq, float pp) {
        type = t;
        id = i;
        name = n;
        qty = q;
        price = p;
        category = c;
        prevQty = pq;
        prevPrice = pp;
    }
};

// =============================================================================
// RESTOCK REQUEST
// =============================================================================
struct RestockRequest {
    int itemID;
    string itemName;
    int currentQty;
    int requestedQty;
};

#endif // MODELS_H
