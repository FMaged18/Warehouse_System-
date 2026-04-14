#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// The Cargo object (Data for the Stack)
struct Cargo {
    int id;
    string description;
    float weight;
};

// Stack Management Class
class CargoStack {
private:
    static const int MAX = 10; 
    Cargo items[MAX];
    int top;

public:
    CargoStack() { top = -1; }

    bool isFull() { return top == MAX - 1; }
    bool isEmpty() { return top == -1; }

    // Push Operation
    void push(int id, string desc, float w) {
        if (isFull()) {
            cout << "\n[!] ERROR: Warehouse stack is full." << endl;
            return;
        }
        top++;
        items[top].id = id;
        items[top].description = desc;
        items[top].weight = w;
        cout << "\n[+] SUCCESS: Cargo ID " << id << " loaded." << endl;
    }

    // Pop Operation
    void pop() {
        if (isEmpty()) {
            cout << "\n[!] ERROR: No cargo to unload." << endl;
            return;
        }
        cout << "\n[-] UNLOADING: Cargo ID " << items[top].id << " removed." << endl;
        top--;
    }

    // Sequential Search
    void searchByID(int searchID) {
        if (isEmpty()) {
            cout << "\n[!] Stack is empty." << endl;
            return;
        }
        bool found = false;
        for (int i = 0; i <= top; i++) {
            if (items[i].id == searchID) {
                cout << "\n[FOUND] ID: " << items[i].id << " | Desc: " << items[i].description << " | Weight: " << items[i].weight << "kg" << endl;
                found = true;
                break;
            }
        }
        if (!found) cout << "\n[!] Cargo ID " << searchID << " not found." << endl;
    }

    // Bubble Sort
    void sortByWeight() {
        if (isEmpty() || top == 0) return;
        for (int i = 0; i < top; i++) {
            for (int j = 0; j < top - i; j++) {
                if (items[j].weight > items[j + 1].weight) {
                    Cargo temp = items[j];
                    items[j] = items[j + 1];
                    items[j + 1] = temp;
                }
            }
        }
        cout << "\n[*] SORTED: Stack reorganized by weight." << endl;
    }

    void displayAll() {
        if (isEmpty()) {
            cout << "\n[!] Warehouse stack is currently empty." << endl;
            return;
        }
        cout << "\n===== CURRENT WAREHOUSE STACK (TOP TO BOTTOM) =====" << endl;
        cout << left << setw(10) << "ID" << setw(20) << "Description" << setw(10) << "Weight" << endl;
        cout << "---------------------------------------------------" << endl;
        for (int i = top; i >= 0; i--) {
            cout << left << setw(10) << items[i].id 
                 << setw(20) << items[i].description 
                 << setw(10) << items[i].weight << "kg" << endl;
        }
    }
};

int main() {
    CargoStack warehouse;
    int choice, id;
    string desc;
    float weight;

    do {
        cout << "\nWAREHOUSE INVENTORY MANAGEMENT SYSTEM (LIFO)";
        cout << "\n1. Load Cargo (Push)";
        cout << "\n2. Unload Cargo (Pop)";
        cout << "\n3. Search Cargo by ID";
        cout << "\n4. Sort Cargo by Weight";
        cout << "\n5. Display All Cargo";
        cout << "\n6. Exit";
        cout << "\nEnter your choice (1-6)>> ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter Cargo ID: "; cin >> id;
                cout << "Enter Description: "; cin.ignore(); getline(cin, desc);
                cout << "Enter Weight (kg): "; cin >> weight;
                warehouse.push(id, desc, weight);
                break;
            case 2:
                warehouse.pop();
                break;
            case 3:
                cout << "Enter Cargo ID to search: "; cin >> id;
                warehouse.searchByID(id);
                break;
            case 4:
                warehouse.sortByWeight();
                break;
            case 5:
                warehouse.displayAll();
                break;
            case 6:
                cout << "Exiting..." << endl;
                break;
        }
    } while (choice != 6);

    return 0;
}