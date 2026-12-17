// Aqua Flow - Water Company Management System
// DSA Lab Final Project | C++17
// Structures: Singly Linked List, Hash Table (Separate Chaining), AVL Tree,
// Queue, Stack (Undo), Merge Sort, and File Handling.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <functional>
#include <limits>
using namespace std;

const double RATE_PER_UNIT = 45.0;
const double SERVICE_FEE = 150.0;
const string DATA_FILE = "water_customers.txt";
const int HASH_SIZE = 101;

struct Customer {
    int id{};
    string name;
    int units{};
    double bill{};
};

double calculateBill(int units) {
    return units * RATE_PER_UNIT + SERVICE_FEE;
}

struct ListNode {
    Customer data;
    ListNode* next;
    explicit ListNode(const Customer& c) : data(c), next(nullptr) {}
};

class CustomerList {
    ListNode* head = nullptr;
public:
    ~CustomerList() { clear(); }
    void clear() {
        while (head) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
    bool add(const Customer& c) {
        if (find(c.id)) return false;
        ListNode* node = new ListNode(c);
        node->next = head;
        head = node;
        return true;
    }
    Customer* find(int id) {
        for (ListNode* p = head; p; p = p->next)
            if (p->data.id == id) return &p->data;
        return nullptr;
    }
    bool remove(int id, Customer& removed) {
        ListNode* p = head;
        ListNode* prev = nullptr;
        while (p && p->data.id != id) { prev = p; p = p->next; }
        if (!p) return false;
        removed = p->data;
        if (prev) prev->next = p->next;
        else head = p->next;
        delete p;
        return true;
    }
    vector<Customer> all() const {
        vector<Customer> result;
        for (ListNode* p = head; p; p = p->next) result.push_back(p->data);
        return result;
    }
    int size() const {
        int count = 0;
        for (ListNode* p = head; p; p = p->next) ++count;
        return count;
    }
};

class HashTable {
    vector<vector<int>> buckets;
    int indexFor(int id) const { return (id % HASH_SIZE + HASH_SIZE) % HASH_SIZE; }
public:
    HashTable() : buckets(HASH_SIZE) {}
    void insert(int id) {
        int i = indexFor(id);
        if (find(id)) return;
        buckets[i].push_back(id);
    }
    bool find(int id) const {
        const auto& bucket = buckets[indexFor(id)];
        return std::find(bucket.begin(), bucket.end(), id) != bucket.end();
    }
    void erase(int id) {
        auto& bucket = buckets[indexFor(id)];
        bucket.erase(remove(bucket.begin(), bucket.end(), id), bucket.end());
    }
};

struct AVLNode {
    int key;
    AVLNode *left, *right;
    int height;
    explicit AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
    AVLNode* root = nullptr;
    int height(AVLNode* n) const { return n ? n->height : 0; }
    int balance(AVLNode* n) const { return n ? height(n->left)-height(n->right) : 0; }
    void update(AVLNode* n) { n->height = 1 + max(height(n->left), height(n->right)); }
    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left; AVLNode* t = x->right;
        x->right = y; y->left = t; update(y); update(x); return x;
    }
    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right; AVLNode* t = y->left;
        y->left = x; x->right = t; update(x); update(y); return y;
    }
    AVLNode* insertNode(AVLNode* n, int key) {
        if (!n) return new AVLNode(key);
        if (key < n->key) n->left = insertNode(n->left, key);
        else if (key > n->key) n->right = insertNode(n->right, key);
        else return n;
        update(n);
        int b = balance(n);
        if (b > 1 && key < n->left->key) return rotateRight(n);
        if (b < -1 && key > n->right->key) return rotateLeft(n);
        if (b > 1 && key > n->left->key) {
            n->left = rotateLeft(n->left); return rotateRight(n);
        }
        if (b < -1 && key < n->right->key) {
            n->right = rotateRight(n->right); return rotateLeft(n);
        }
        return n;
    }
    AVLNode* minNode(AVLNode* n) const {
        while (n->left) n = n->left;
        return n;
    }
    AVLNode* eraseNode(AVLNode* n, int key) {
        if (!n) return nullptr;
        if (key < n->key) n->left = eraseNode(n->left, key);
        else if (key > n->key) n->right = eraseNode(n->right, key);
        else {
            if (!n->left || !n->right) {
                AVLNode* child = n->left ? n->left : n->right;
                if (!child) { delete n; return nullptr; }
                AVLNode* old = n; n = child; delete old;
            } else {
                AVLNode* successor = minNode(n->right);
                n->key = successor->key;
                n->right = eraseNode(n->right, successor->key);
            }
        }
        update(n);
        int b = balance(n);
        if (b > 1 && balance(n->left) >= 0) return rotateRight(n);
        if (b > 1 && balance(n->left) < 0) {
            n->left = rotateLeft(n->left); return rotateRight(n);
        }
        if (b < -1 && balance(n->right) <= 0) return rotateLeft(n);
        if (b < -1 && balance(n->right) > 0) {
            n->right = rotateRight(n->right); return rotateLeft(n);
        }
        return n;
    }
    void inorderNode(AVLNode* n, vector<int>& ids) const {
        if (!n) return;
        inorderNode(n->left, ids); ids.push_back(n->key); inorderNode(n->right, ids);
    }
    void destroy(AVLNode* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }
public:
    ~AVLTree() { destroy(root); }
    void insert(int id) { root = insertNode(root, id); }
    void erase(int id) { root = eraseNode(root, id); }
    vector<int> sortedIDs() const {
        vector<int> ids; inorderNode(root, ids); return ids;
    }
};

struct Complaint {
    int requestNo;
    int customerID;
    string description;
};

class ComplaintQueue {
    vector<Complaint> items;
    size_t frontIndex = 0;
    int nextNumber = 1;
public:
    void enqueue(int customerID, const string& text) {
        items.push_back({nextNumber++, customerID, text});
    }
    bool dequeue(Complaint& c) {
        if (frontIndex >= items.size()) return false;
        c = items[frontIndex++];
        if (frontIndex > 20 && frontIndex * 2 > items.size()) {
            items.erase(items.begin(), items.begin() + static_cast<long>(frontIndex));
            frontIndex = 0;
        }
        return true;
    }
    bool empty() const { return frontIndex >= items.size(); }
    void display() const {
        if (empty()) { cout << "No pending complaints.\n"; return; }
        for (size_t i = frontIndex; i < items.size(); ++i)
            cout << "#" << items[i].requestNo << " | Customer "
                 << items[i].customerID << " | " << items[i].description << '\n';
    }
};

enum class ActionType { ADD, UPDATE, DELETE };
struct UndoAction {
    ActionType type;
    Customer before;
    Customer after;
};

class AquaFlow {
    CustomerList customers;
    HashTable hashIndex;
    AVLTree idTree;
    ComplaintQueue complaints;
    vector<UndoAction> undoStack;

    void indexAdd(const Customer& c) {
        hashIndex.insert(c.id); idTree.insert(c.id);
    }
    void indexRemove(int id) {
        hashIndex.erase(id); idTree.erase(id);
    }
    bool addCustomer(const Customer& c, bool recordUndo = true) {
        if (c.name.empty() || c.units < 0 || hashIndex.find(c.id)) return false;
        if (!customers.add(c)) return false;
        indexAdd(c);
        if (recordUndo) undoStack.push_back({ActionType::ADD, {}, c});
        return true;
    }
    void printCustomer(const Customer& c) const {
        cout << left << setw(10) << c.id << setw(24) << c.name
             << setw(10) << c.units << "Rs. " << fixed << setprecision(2) << c.bill << '\n';
    }
    void printHeader() const {
        cout << left << setw(10) << "ID" << setw(24) << "Customer Name"
             << setw(10) << "Units" << "Bill\n";
        cout << string(58, '-') << '\n';
    }
    int readInt(const string& prompt) const {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return value; }
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    string readLine(const string& prompt) const {
        string value; cout << prompt; getline(cin, value); return value;
    }
    void displayAll() const {
        auto records = customers.all();
        if (records.empty()) { cout << "No customer records found.\n"; return; }
        printHeader();
        for (const auto& c : records) printCustomer(c);
    }
    void searchCustomer() const {
        int id = readInt("Enter customer ID: ");
        if (!hashIndex.find(id)) { cout << "Customer not found.\n"; return; }
        // The hash table confirms the key; the linked list supplies its single source of truth.
        Customer* c = const_cast<CustomerList&>(customers).find(id);
        if (c) { printHeader(); printCustomer(*c); }
    }
    void updateCustomer() {
        int id = readInt("Enter customer ID to update: ");
        Customer* c = customers.find(id);
        if (!c) { cout << "Customer not found.\n"; return; }
        Customer old = *c;
        int units = readInt("Enter new water units: ");
        if (units < 0) { cout << "Units cannot be negative.\n"; return; }
        c->units = units; c->bill = calculateBill(units);
        undoStack.push_back({ActionType::UPDATE, old, *c});
        cout << "Usage updated. New bill: Rs. " << c->bill << '\n';
    }
    void deleteCustomer() {
        int id = readInt("Enter customer ID to delete: ");
        Customer removed;
        if (!customers.remove(id, removed)) { cout << "Customer not found.\n"; return; }
        indexRemove(id);
        undoStack.push_back({ActionType::DELETE, removed, {}});
        cout << "Customer deleted.\n";
    }
    void undo() {
        if (undoStack.empty()) { cout << "Nothing to undo.\n"; return; }
        UndoAction a = undoStack.back(); undoStack.pop_back();
        if (a.type == ActionType::ADD) {
            Customer discarded; customers.remove(a.after.id, discarded); indexRemove(a.after.id);
        } else if (a.type == ActionType::UPDATE) {
            Customer* c = customers.find(a.before.id);
            if (c) *c = a.before;
        } else {
            addCustomer(a.before, false);
        }
        cout << "Last customer operation has been undone.\n";
    }
    void showSortedReport() const {
        auto records = customers.all();
        if (records.empty()) { cout << "No records to sort.\n"; return; }
        cout << "Sort by: 1-ID  2-Name  3-Units  4-Bill\n";
        int choice = readInt("Choice: ");
        auto lessByChoice = [choice](const Customer& a, const Customer& b) {
            if (choice == 2) return a.name < b.name;
            if (choice == 3) return a.units < b.units;
            if (choice == 4) return a.bill < b.bill;
            return a.id < b.id;
        };
        // Merge Sort on a temporary vector; the primary linked list is not changed.
        function<void(int,int)> mergeSort;
        function<void(int,int,int)> mergeRange;
        vector<Customer> temp(records.size());
        mergeRange = [&](int left, int mid, int right) {
            int i = left, j = mid + 1, k = left;
            while (i <= mid && j <= right)
                temp[k++] = lessByChoice(records[j], records[i]) ? records[j++] : records[i++];
            while (i <= mid) temp[k++] = records[i++];
            while (j <= right) temp[k++] = records[j++];
            for (int x = left; x <= right; ++x) records[x] = temp[x];
        };
        mergeSort = [&](int left, int right) {
            if (left >= right) return;
            int mid = left + (right-left)/2;
            mergeSort(left, mid); mergeSort(mid+1, right);
            mergeRange(left, mid, right);
        };
        mergeSort(0, static_cast<int>(records.size())-1);
        printHeader(); for (const auto& c : records) printCustomer(c);
    }
    void revenueSummary() const {
        auto records = customers.all();
        long long units = 0; double revenue = 0;
        for (const auto& c : records) { units += c.units; revenue += c.bill; }
        cout << "Total customers: " << records.size() << "\nTotal units: " << units
             << "\nTotal billed revenue: Rs. " << fixed << setprecision(2) << revenue << '\n';
    }
    void addComplaint() {
        int id = readInt("Customer ID: ");
        if (!hashIndex.find(id)) { cout << "Customer does not exist.\n"; return; }
        string description = readLine("Complaint description: ");
        if (description.empty()) { cout << "Description cannot be empty.\n"; return; }
        complaints.enqueue(id, description);
        cout << "Complaint added to the end of the queue.\n";
    }
    void processComplaint() {
        Complaint c;
        if (!complaints.dequeue(c)) { cout << "No pending complaints.\n"; return; }
        cout << "Processed request #" << c.requestNo << " for customer "
             << c.customerID << ": " << c.description << '\n';
    }
    void displayAVL() const {
        auto ids = idTree.sortedIDs();
        if (ids.empty()) { cout << "No customers.\n"; return; }
        printHeader();
        for (int id : ids) {
            Customer* c = const_cast<CustomerList&>(customers).find(id);
            if (c) printCustomer(*c);
        }
    }
public:
    void load() {
        ifstream in(DATA_FILE);
        if (!in) return;
        Customer c;
        while (in >> c.id) {
            in.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!getline(in, c.name)) break;
            if (!(in >> c.units)) break;
            in.ignore(numeric_limits<streamsize>::max(), '\n');
            c.bill = calculateBill(c.units);
            addCustomer(c, false);
        }
    }
    void save() const {
        ofstream out(DATA_FILE);
        if (!out) { cout << "Error: could not save data file.\n"; return; }
        for (const auto& c : customers.all())
            out << c.id << '\n' << c.name << '\n' << c.units << '\n';
        cout << "Customer records saved to " << DATA_FILE << ".\n";
    }
    void run() {
        load();
        cout << "============================================\n"
             << "       AQUA FLOW - WATER COMPANY SYSTEM\n"
             << "============================================\n";
        while (true) {
            cout << "\n1 Add customer       2 Display all\n"
                 << "3 Search by ID       4 Display ID order (AVL)\n"
                 << "5 Update water units 6 Delete customer\n"
                 << "7 Add complaint      8 Process complaint\n"
                 << "9 Undo last change   10 Sorted report\n"
                 << "11 Revenue summary   12 Save records\n"
                 << "13 View complaints   0 Save and exit\n";
            int option = readInt("Select option: ");
            switch (option) {
                case 1: {
                    Customer c;
                    c.id = readInt("Customer ID: ");
                    c.name = readLine("Customer name: ");
                    c.units = readInt("Water units: ");
                    if (c.units >= 0) {
                        c.bill = calculateBill(c.units);
                        if (addCustomer(c)) cout << "Customer added. Bill = Rs. " << c.bill << '\n';
                        else cout << "Invalid details or duplicate customer ID.\n";
                    } else cout << "Units cannot be negative.\n";
                    break;
                }
                case 2: displayAll(); break;
                case 3: searchCustomer(); break;
                case 4: displayAVL(); break;
                case 5: updateCustomer(); break;
                case 6: deleteCustomer(); break;
                case 7: addComplaint(); break;
                case 8: processComplaint(); break;
                case 9: undo(); break;
                case 10: showSortedReport(); break;
                case 11: revenueSummary(); break;
                case 12: save(); break;
                case 13: complaints.display(); break;
                case 0: save(); cout << "Thank you for using Aqua Flow.\n"; return;
                default: cout << "Choose a valid menu option.\n";
            }
        }
    }
};

int main() {
    AquaFlow application;
    application.run();
    return 0;
}
