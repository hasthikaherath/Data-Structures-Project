#include "InventorySystem.h"
#include <fstream>
#include <iomanip>
#include <cctype>
#include <sstream>

using namespace std;

// =========================================================================
// HELPER: ESCAPE JSON STRING
// =========================================================================
string escapeJson(const string& s) {
    ostringstream o;
    for (char c : s) {
        if (c == '"') o << "\\\"";
        else if (c == '\\') o << "\\\\";
        else if (c == '\b') o << "\\b";
        else if (c == '\f') o << "\\f";
        else if (c == '\n') o << "\\n";
        else if (c == '\r') o << "\\r";
        else if (c == '\t') o << "\\t";
        else o << c;
    }
    return o.str();
}

// =========================================================================
// CONSTRUCTOR
// =========================================================================
InventorySystem::InventorySystem() {
    head = NULL;
    tail = NULL;
    count = 0;
    nextID = 1001;
    restockThreshold = 5;
    bstRoot = NULL;

    loadFromFile();
}

// =========================================================================
// DESTRUCTOR
// =========================================================================
InventorySystem::~InventorySystem() {
    saveToFile();
    Node* cur = head;
    while (cur != NULL) {
        Node* temp = cur;
        cur = cur->next;
        delete temp;
    }
    freeBST(bstRoot);
}

// =========================================================================
// HELPER: CONVERT STRING TO LOWERCASE
// =========================================================================
string InventorySystem::toLowerCase(string str) {
    string lowerStr = "";
    for (char c : str) {
        lowerStr += tolower(c);
    }
    return lowerStr;
}

// =========================================================================
// FIND BY ID
// =========================================================================
Node* InventorySystem::findByID(int id) {
    Node* cur = head;
    while (cur != NULL) {
        if (cur->id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

// =========================================================================
// BST INSERT 
// =========================================================================
BSTNode* InventorySystem::bstInsert(BSTNode* root, int id, string name) {
    if (root == NULL) {
        return new BSTNode(id, name);
    }

    string nameLower = toLowerCase(name);
    string rootNameLower = toLowerCase(root->name);

    if (nameLower < rootNameLower) {
        root->left = bstInsert(root->left, id, name);
    } else if (nameLower > rootNameLower) {
        root->right = bstInsert(root->right, id, name);
    }
    return root;
}

// =========================================================================
// BST MIN
// =========================================================================
BSTNode* InventorySystem::bstMin(BSTNode* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

// =========================================================================
// BST REMOVE 
// =========================================================================
BSTNode* InventorySystem::bstRemove(BSTNode* root, string name) {
    if (root == NULL) {
        return NULL;
    }

    string nameLower = toLowerCase(name);
    string rootNameLower = toLowerCase(root->name);

    if (nameLower < rootNameLower) {
        root->left = bstRemove(root->left, name);
    } else if (nameLower > rootNameLower) {
        root->right = bstRemove(root->right, name);
    } else {
        if (root->left == NULL) {
            BSTNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            BSTNode* temp = root->left;
            delete root;
            return temp;
        }
        BSTNode* temp = bstMin(root->right);
        root->itemID = temp->itemID;
        root->name = temp->name;
        root->right = bstRemove(root->right, temp->name);
    }
    return root;
}

// =========================================================================
// BST DISPLAY (Used for sorting)
// =========================================================================
void InventorySystem::bstInorder(BSTNode* root, bool asJson) {
    if (root == NULL) {
        return;
    }
    bstInorder(root->left, asJson);
    Node* item = findByID(root->itemID);
    if (item != NULL) {
        if (!asJson) printRow(item);
    }
    bstInorder(root->right, asJson);
}

// =========================================================================
// FREE BST
// =========================================================================
void InventorySystem::freeBST(BSTNode* root) {
    if (root == NULL) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    delete root;
}

// =========================================================================
// PRINT HEADER
// =========================================================================
void InventorySystem::printHeader() {
    cout << "\n------------------------------------------------------------------\n";
    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Qty"
         << setw(10) << "Price"
         << setw(15) << "Category" << "\n";
    cout << "------------------------------------------------------------------\n";
}

// =========================================================================
// PRINT ROW
// =========================================================================
void InventorySystem::printRow(Node* n) {
    cout << left << setw(10) << n->id
         << setw(20) << n->name
         << setw(10) << n->qty
         << setw(10) << n->price
         << setw(15) << n->category << "\n";
}

// =========================================================================
// SAVE TO FILE
// =========================================================================
void InventorySystem::saveToFile() {
    ofstream fout("inventory.csv");
    Node* cur = head;
    while (cur != NULL) {
        fout << cur->id << ","
             << cur->name << ","
             << cur->qty << ","
             << cur->price << ","
             << cur->category << "\n";
        cur = cur->next;
    }
    fout.close();
}

// =========================================================================
// LOAD FROM FILE
// =========================================================================
void InventorySystem::loadFromFile() {
    ifstream fin("inventory.csv");
    if (!fin) {
        return;
    }

    while (!fin.eof()) {
        int id;
        string name;
        int qty;
        float price;
        string category;
        char comma;

        fin >> id >> comma;
        if (fin.fail()) {
            break;
        }

        getline(fin, name, ',');
        fin >> qty >> comma;
        fin >> price >> comma;
        getline(fin, category);

        Node* newNode = new Node(id, name, qty, price, category);

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        bstRoot = bstInsert(bstRoot, id, name);
        count++;

        if (id >= nextID) {
            nextID = id + 1;
        }
    }
    fin.close();
}

// =========================================================================
// CHECK IF IN RESTOCK QUEUE
// =========================================================================
bool InventorySystem::isInRestockQueue(int id) {
    queue<RestockRequest> temp = restockQ;
    while (!temp.empty()) {
        if (temp.front().itemID == id) {
            return true;
        }
        temp.pop();
    }
    return false;
}

// =========================================================================
// CHECK RESTOCK
// =========================================================================
void InventorySystem::checkRestock(Node* n) {
    if (n->qty <= restockThreshold && !isInRestockQueue(n->id)) {
        RestockRequest r;
        r.itemID = n->id;
        r.itemName = n->name;
        r.currentQty = n->qty;
        r.requestedQty = 20;

        restockQ.push(r);
        cout << "\n[LOW STOCK] Restock request added for " << n->name << ".\n";
    }
}

// =========================================================================
// INTERNAL DELETE
// =========================================================================
void InventorySystem::internalDelete(int id) {
    Node* n = findByID(id);
    if (n == NULL) return;

    bstRoot = bstRemove(bstRoot, n->name);

    if (n == head) head = n->next;
    if (n == tail) tail = n->prev;
    if (n->prev != NULL) n->prev->next = n->next;
    if (n->next != NULL) n->next->prev = n->prev;

    delete n;
    count--;
    saveToFile();
}

// =========================================================================
// INTERNAL RESTORE
// =========================================================================
void InventorySystem::internalRestore(int id, string name, int qty, float price, string category) {
    Node* newNode = new Node(id, name, qty, price, category);
    
    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    bstRoot = bstInsert(bstRoot, newNode->id, newNode->name);
    count++;
    saveToFile();
}

// =========================================================================
// ADD ITEM
// =========================================================================
void InventorySystem::addItem(string name, int qty, float price, string category) {
    if (name.find(',') != string::npos || category.find(',') != string::npos) {
        cout << "Error: Commas (,) are not allowed in names or categories.\n";
        return;
    }

    if (qty < 0 || price < 0.0) {
        cout << "Error: Quantity and price cannot be negative.\n";
        return;
    }

    Node* cur = head;
    while (cur != NULL) {
        if (toLowerCase(cur->name) == toLowerCase(name)) {
            cout << "Item already exists.\n";
            return;
        }
        cur = cur->next;
    }

    undoStack.push(Operation("ADD", nextID, "", 0, 0.0, "", 0, 0.0));

    Node* newNode = new Node(nextID, name, qty, price, category);
    nextID++;

    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    bstRoot = bstInsert(bstRoot, newNode->id, newNode->name);
    count++;

    saveToFile();
    cout << "Item added successfully.\n";
    checkRestock(newNode);
}

// =========================================================================
// DELETE ITEM
// =========================================================================
void InventorySystem::deleteItem(int id) {
    Node* n = findByID(id);

    if (n == NULL) {
        cout << "Item not found.\n";
        return;
    }

    undoStack.push(Operation("DELETE", n->id, n->name, n->qty, n->price, n->category, 0, 0.0));

    internalDelete(id);
    cout << "Item deleted.\n";
}

// =========================================================================
// UPDATE QUANTITY
// =========================================================================
void InventorySystem::updateQty(int id, int qty) {
    if (qty < 0) {
        cout << "Error: Quantity cannot be negative.\n";
        return;
    }

    Node* n = findByID(id);

    if (n == NULL) {
        cout << "Item not found.\n";
        return;
    }

    undoStack.push(Operation("UPDATE_QTY", n->id, "", 0, 0.0, "", n->qty, 0.0));

    n->qty = qty;
    saveToFile();
    cout << "Quantity updated.\n";
    checkRestock(n);
}

// =========================================================================
// UPDATE PRICE
// =========================================================================
void InventorySystem::updatePrice(int id, float price) {
    if (price < 0.0) {
        cout << "Error: Price cannot be negative.\n";
        return;
    }

    Node* n = findByID(id);

    if (n == NULL) {
        cout << "Item not found.\n";
        return;
    }

    undoStack.push(Operation("UPDATE_PRICE", n->id, "", 0, 0.0, "", 0, n->price));

    n->price = price;
    saveToFile();
    cout << "Price updated.\n";
}

// =========================================================================
// UNDO LAST ACTION
// =========================================================================
void InventorySystem::undo() {
    if (undoStack.empty()) {
        cout << "Nothing to undo.\n";
        return;
    }

    Operation op = undoStack.top();
    undoStack.pop();

    if (op.type == "ADD") {
        internalDelete(op.id);
        cout << "Undo successful: Reverted the 'Add Item' operation.\n";
    } 
    else if (op.type == "DELETE") {
        internalRestore(op.id, op.name, op.qty, op.price, op.category);
        cout << "Undo successful: Reverted the 'Delete Item' operation. Item restored.\n";
    } 
    else if (op.type == "UPDATE_QTY" || op.type == "RESTOCK") {
        Node* n = findByID(op.id);
        if (n != NULL) {
            n->qty = op.prevQty;
            saveToFile();
            cout << "Undo successful: Reverted the quantity update.\n";
        }
    } 
    else if (op.type == "UPDATE_PRICE") {
        Node* n = findByID(op.id);
        if (n != NULL) {
            n->price = op.prevPrice;
            saveToFile();
            cout << "Undo successful: Reverted the price update.\n";
        }
    }
}

// =========================================================================
// DISPLAY FORWARD
// =========================================================================
void InventorySystem::displayForward() {
    if (head == NULL) {
        cout << "Inventory empty.\n";
        return;
    }
    Node* cur = head;
    printHeader();
    while (cur != NULL) {
        printRow(cur);
        cur = cur->next;
    }
}

// =========================================================================
// DISPLAY BACKWARD
// =========================================================================
void InventorySystem::displayBackward() {
    if (tail == NULL) {
        cout << "Inventory empty.\n";
        return;
    }
    Node* cur = tail;
    printHeader();
    while (cur != NULL) {
        printRow(cur);
        cur = cur->prev;
    }
}

// =========================================================================
// DISPLAY SORTED BY NAME
// =========================================================================
void InventorySystem::displaySortedByName() {
    if (bstRoot == NULL) {
        cout << "Inventory empty.\n";
        return;
    }
    printHeader();
    bstInorder(bstRoot);
}

// =========================================================================
// SEARCH BY ID
// =========================================================================
void InventorySystem::searchByID(int id) {
    Node* n = findByID(id);
    if (n == NULL) {
        cout << "Item not found.\n";
        return;
    }
    printHeader();
    printRow(n);
}

// =========================================================================
// VIEW RESTOCK QUEUE
// =========================================================================
void InventorySystem::viewRestockQueue() {
    if (restockQ.empty()) {
        cout << "No pending restock requests.\n";
        return;
    }
    queue<RestockRequest> temp = restockQ;
    while (!temp.empty()) {
        RestockRequest r = temp.front();
        cout << "ID: " << r.itemID
             << "  Name: " << r.itemName
             << "  Request Qty: " << r.requestedQty
             << endl;
        temp.pop();
    }
}

// =========================================================================
// PROCESS RESTOCK
// =========================================================================
void InventorySystem::processRestock() {
    if (restockQ.empty()) {
        cout << "No pending requests.\n";
        return;
    }

    RestockRequest r = restockQ.front();
    restockQ.pop();

    Node* n = findByID(r.itemID);

    if (n != NULL) {
        undoStack.push(Operation("RESTOCK", n->id, "", 0, 0.0, "", n->qty, 0.0));

        n->qty += r.requestedQty;
        saveToFile();
        cout << "Restocked " << r.itemName << " successfully.\n";
    } else {
        cout << "Item '" << r.itemName << "' no longer exists. Request discarded.\n";
    }
}

// =========================================================================
// API MODE METHODS
// =========================================================================
string InventorySystem::apiGetAllItems() {
    stringstream ss;
    ss << "[";
    Node* cur = head;
    while (cur != NULL) {
        ss << "{\"id\":" << cur->id << ",\"name\":\"" << escapeJson(cur->name) 
           << "\",\"qty\":" << cur->qty << ",\"price\":" << cur->price 
           << ",\"category\":\"" << escapeJson(cur->category) << "\"}";
        if (cur->next != NULL) ss << ",";
        cur = cur->next;
    }
    ss << "]";
    return ss.str();
}

string InventorySystem::apiGetItem(int id) {
    Node* n = findByID(id);
    if (n == NULL) return "{\"error\": \"Item not found\"}";
    
    stringstream ss;
    ss << "{\"id\":" << n->id << ",\"name\":\"" << escapeJson(n->name) 
       << "\",\"qty\":" << n->qty << ",\"price\":" << n->price 
       << ",\"category\":\"" << escapeJson(n->category) << "\"}";
    return ss.str();
}

string InventorySystem::apiGetRestockQueue() {
    stringstream ss;
    ss << "[";
    queue<RestockRequest> temp = restockQ;
    while (!temp.empty()) {
        RestockRequest r = temp.front();
        ss << "{\"itemID\":" << r.itemID << ",\"itemName\":\"" << escapeJson(r.itemName) 
           << "\",\"currentQty\":" << r.currentQty << ",\"requestedQty\":" << r.requestedQty << "}";
        temp.pop();
        if (!temp.empty()) ss << ",";
    }
    ss << "]";
    return ss.str();
}
