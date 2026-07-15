#ifndef INVENTORY_SYSTEM_H
#define INVENTORY_SYSTEM_H

#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include "models.h"

using namespace std;

class InventorySystem {
private:
    Node* head;
    Node* tail;

    int count;
    int nextID;
       
    int restockThreshold;

    queue<RestockRequest> restockQ;
    stack<Operation> undoStack; 
    BSTNode* bstRoot;

    string toLowerCase(string str);
    Node* findByID(int id);
    BSTNode* bstInsert(BSTNode* root, int id, string name);
    BSTNode* bstMin(BSTNode* root);
    BSTNode* bstRemove(BSTNode* root, string name);
    void bstInorder(BSTNode* root, bool asJson = false);
    void freeBST(BSTNode* root);

    void printHeader();
    void printRow(Node* n);

    void saveToFile();
    void loadFromFile();

    bool isInRestockQueue(int id);
    void checkRestock(Node* n);

    void internalDelete(int id);
    void internalRestore(int id, string name, int qty, float price, string category);

public:
    InventorySystem();
    ~InventorySystem();

    void addItem(string name, int qty, float price, string category);
    void deleteItem(int id);
    void updateQty(int id, int qty);
    void updatePrice(int id, float price);
    void undo();

    void displayForward();
    void displayBackward();
    void displaySortedByName();
    void searchByID(int id);
    void viewRestockQueue();
    void processRestock();

    // API Mode versions that return JSON strings
    string apiGetAllItems();
    string apiGetItem(int id);
    string apiGetRestockQueue();
};

#endif // INVENTORY_SYSTEM_H
