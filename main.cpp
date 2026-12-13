// Binary Search Tree using a linked representation
#include <iostream>
#include <limits>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BST {
    Node* root = nullptr;

    static Node* minNode(Node* n) { while (n && n->left)  n = n->left;  return n; }
    static Node* maxNode(Node* n) { while (n && n->right) n = n->right; return n; }

    Node* find(int key) const {
        Node* cur = root;
        while (cur && cur->key != key)
            cur = key < cur->key ? cur->left : cur->right;
        return cur;
    }

    Node* removeFrom(Node* n, int key) {
        if (!n) return nullptr;
        if (key < n->key)      n->left  = removeFrom(n->left, key);
        else if (key > n->key) n->right = removeFrom(n->right, key);
        else {
            // case 1 and 2: zero or one child
            if (!n->left || !n->right) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            // case 3: two children, replace with successor
            Node* s = minNode(n->right);
            n->key = s->key;
            n->right = removeFrom(n->right, s->key);
        }
        return n;
    }

    static void print(Node* n, int depth) {
        if (!n) return;
        print(n->right, depth + 1);
        for (int i = 0; i < depth; i++) cout << "    ";
        cout << n->key << '\n';
        print(n->left, depth + 1);
    }

    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    ~BST() { destroy(root); }

    bool contains(int key) const { return find(key) != nullptr; }

    bool insert(int key) {
        Node** cur = &root;
        while (*cur) {
            if (key == (*cur)->key) return false;
            cur = key < (*cur)->key ? &(*cur)->left : &(*cur)->right;
        }
        *cur = new Node(key);
        return true;
    }

    bool remove(int key) {
        if (!contains(key)) return false;
        root = removeFrom(root, key);
        return true;
    }

    Node* minimum() const { return minNode(root); }
    Node* maximum() const { return maxNode(root); }

    Node* predecessor(int key) const {
        Node* n = find(key);
        if (!n) return nullptr;
        if (n->left) return maxNode(n->left);
        Node* result = nullptr;
        for (Node* cur = root; cur != n; ) {
            if (key > cur->key) { result = cur; cur = cur->right; }
            else cur = cur->left;
        }
        return result;
    }

    Node* successor(int key) const {
        Node* n = find(key);
        if (!n) return nullptr;
        if (n->right) return minNode(n->right);
        Node* result = nullptr;
        for (Node* cur = root; cur != n; ) {
            if (key < cur->key) { result = cur; cur = cur->left; }
            else cur = cur->right;
        }
        return result;
    }

    void display() const {
        if (!root) cout << "Tree is empty\n";
        else print(root, 0);
    }
};

bool readInt(const char* prompt, int& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) return true;
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a whole number\n";
    }
}

void show(const char* label, Node* n) {
    if (n) cout << label << ": " << n->key << '\n';
    else   cout << label << ": none\n";
}

int main() {
    BST tree;
    int choice, key;
    while (true) {
        cout << "\n1.Insert 2.Delete 3.Min 4.Max 5.Predecessor 6.Successor 7.Display 0.Exit\n";
        if (!readInt("Choice: ", choice) || choice == 0) break;
        if (choice == 3)      show("Min", tree.minimum());
        else if (choice == 4) show("Max", tree.maximum());
        else if (choice == 7) tree.display();
        else if (choice == 1 || choice == 2 || choice == 5 || choice == 6) {
            if (!readInt("Key: ", key)) break;
            if (choice == 1)      cout << (tree.insert(key) ? "Inserted\n" : "Already exists\n");
            else if (choice == 2) cout << (tree.remove(key) ? "Deleted\n" : "Not found\n");
            else if (!tree.contains(key)) cout << "Not found\n";
            else if (choice == 5) show("Predecessor", tree.predecessor(key));
            else                  show("Successor", tree.successor(key));
        } else cout << "Invalid choice\n";
    }
}
