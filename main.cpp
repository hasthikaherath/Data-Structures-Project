#include "InventorySystem.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

// Helper to split a string but respect quotes for name and category
vector<string> parseCommand(const string& input) {
    vector<string> args;
    string current = "";
    bool inQuotes = false;

    for (char c : input) {
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ' ' && !inQuotes) {
            if (!current.empty()) {
                args.push_back(current);
                current = "";
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) {
        args.push_back(current);
    }
    return args;
}

int main(int argc, char* argv[]) {
    InventorySystem inv;
    bool apiMode = false;

    for (int i = 1; i < argc; i++) {
        if (string(argv[i]) == "--api") {
            apiMode = true;
        }
    }

    if (apiMode) {
        string line;
        while (getline(cin, line)) {
            if (line.empty()) continue;
            
            vector<string> args = parseCommand(line);
            if (args.empty()) continue;

            string cmd = args[0];

            if (cmd == "GET_ALL") {
                cout << inv.apiGetAllItems() << endl;
            } 
            else if (cmd == "GET_ID" && args.size() >= 2) {
                cout << inv.apiGetItem(stoi(args[1])) << endl;
            }
            else if (cmd == "ADD" && args.size() >= 5) {
                string name = args[1];
                int qty = stoi(args[2]);
                float price = stof(args[3]);
                string category = args[4];
                inv.addItem(name, qty, price, category);
                cout << "{\"status\": \"success\"}" << endl;
            }
            else if (cmd == "DELETE" && args.size() >= 2) {
                inv.deleteItem(stoi(args[1]));
                cout << "{\"status\": \"success\"}" << endl;
            }
            else if (cmd == "UPDATE_QTY" && args.size() >= 3) {
                inv.updateQty(stoi(args[1]), stoi(args[2]));
                cout << "{\"status\": \"success\"}" << endl;
            }
            else if (cmd == "UPDATE_PRICE" && args.size() >= 3) {
                inv.updatePrice(stoi(args[1]), stof(args[2]));
                cout << "{\"status\": \"success\"}" << endl;
            }
            else if (cmd == "UNDO") {
                inv.undo();
                cout << "{\"status\": \"success\"}" << endl;
            }
            else if (cmd == "GET_RESTOCK") {
                cout << inv.apiGetRestockQueue() << endl;
            }
            else if (cmd == "PROCESS_RESTOCK") {
                inv.processRestock();
                cout << "{\"status\": \"success\"}" << endl;
            }
            else {
                cout << "{\"error\": \"Unknown command or invalid arguments\"}" << endl;
            }
        }
        return 0;
    }

    // Interactive CLI Mode (Original Behavior)
    int choice;
    do {
        cout << "\n========== INVENTORY MENU ==========\n";
        cout << "1. Add Item\n";
        cout << "2. Delete Item\n";
        cout << "3. Update Quantity\n";
        cout << "4. Update Price\n";
        cout << "5. Display Forward\n";
        cout << "6. Display Backward\n";
        cout << "7. Display Sorted By Name\n";
        cout << "8. Search By ID\n";
        cout << "9. View Restock Queue\n";
        cout << "10. Process Restock\n";
        cout << "11. Undo Last Action\n"; 
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input! Please enter a valid number.\n";
            choice = -1; 
            continue;
        }

        if (choice == 1) {
            string name;
            int qty;
            float price;
            string category;

            cin.ignore();
            cout << "Name: ";
            getline(cin, name);
            cout << "Quantity: ";
            cin >> qty;
            cout << "Price: ";
            cin >> price;
            cin.ignore();
            cout << "Category: ";
            getline(cin, category);

            inv.addItem(name, qty, price, category);
        }
        else if (choice == 2) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            inv.deleteItem(id);
        }
        else if (choice == 3) {
            int id;
            int qty;
            cout << "Enter ID: ";
            cin >> id;
            cout << "New Quantity: ";
            cin >> qty;
            inv.updateQty(id, qty);
        }
        else if (choice == 4) {
            int id;
            float price;
            cout << "Enter ID: ";
            cin >> id;
            cout << "New Price: ";
            cin >> price;
            inv.updatePrice(id, price);
        }
        else if (choice == 5) {
            inv.displayForward();
        }
        else if (choice == 6) {
            inv.displayBackward();
        }
        else if (choice == 7) {
            inv.displaySortedByName();
        }
        else if (choice == 8) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            inv.searchByID(id);
        }
        else if (choice == 9) {
            inv.viewRestockQueue();
        }
        else if (choice == 10) {
            inv.processRestock();
        }
        else if (choice == 11) {
            inv.undo();
        }

    } while (choice != 0);

    return 0;
}