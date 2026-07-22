#pragma once
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

template <typename TName, typename TNumber>
class BST {
public:
    class Node {
    public:
        TName name;
        TNumber number;
        Node* left;
        Node* right;

        Node(TName n, TNumber num) {
            name = n;
            number = num;
            left = nullptr;
            right = nullptr;
        }
    };

private:
    Node* root;

    Node* insert(Node* node, TName name, TNumber number) {
        if (!node)
            return new Node(name, number);

        if (number < node->number)
            node->left = insert(node->left, name, number);
        else if (number > node->number)
            node->right = insert(node->right, name, number);
        else
            return nullptr; // in gui (number already exist)

        return node;
    }

    Node* findMin(Node* node) {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* remove(Node* node, TNumber number) {
        if (node==NULL)
            return nullptr;

        if (number < node->number)
            node->left = remove(node->left, number);

        else if (number > node->number)
            node->right = remove(node->right, number);

        else {
            if (node->left==NULL && node->right==NULL) {
                delete node;
                return nullptr;
            }

            if (node->left==NULL && node->right!=NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->left!=NULL && node->right==NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = findMin(node->right);
            node->name = temp->name;
            node->number = temp->number;
            node->right = remove(node->right, temp->number);
        }
        return node;
    }

    Node* removeByName(Node* node, TName name) {
        if (node==NULL)
            return nullptr;

        node->left = removeByName(node->left, name);
        node->right = removeByName(node->right, name);

        if (node->name == name) {
            if (node->left==NULL && node->right==NULL) {
                delete node;
                return nullptr;
            }
            if (node->left==NULL && node->right) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            if (node->left && node->right==NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            Node* temp = findMin(node->right);
            node->name = temp->name;
            node->number = temp->number;
            node->right = remove(node->right, temp->number);
            return node;
        }



        return node;
    }


    Node* searchByNumber(Node* node, TNumber number) {
        if (!node) return nullptr;

        if (number < node->number)
            return searchByNumber(node->left, number);
        else if (number > node->number)
            return searchByNumber(node->right, number);
        else
            return node;
    }

    Node* searchByName(Node* node, TName name) {
        if (!node) return nullptr;

        if (node->name == name)
            return node;

        Node* leftResult = searchByName(node->left, name);
        if (leftResult) return leftResult;

        return searchByName(node->right, name);
    }

    void print(Node* node) {
        if (!node) return;
        print(node->left);
        cout << node->name << " - " << node->number << endl;
        print(node->right);
    }

    void saveToFile(Node* node, ofstream& out) {
        if (!node) return;
        saveToFile(node->left, out);
        out << node->name << "|" << node->number << "\n";
        saveToFile(node->right, out);
    }

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:

    std::string filePath = "contacts.txt";

    void setFilePath(const std::string& path) {
        filePath = path;
    }

    BST() : root(nullptr) {}

    ~BST() {
        saveFile();
        clear(root);
        root = nullptr;
    }

    bool insert(TName name, TNumber number) {
        Node* result = insert(root, name, number);
        if (root == nullptr) {
            root = result;
            return true;
        }
        return result != nullptr;
    }

    void remove(TNumber number) {
        root = remove(root, number);
    }

    void removeByName(TName name) {
        root = removeByName(root, name);
    }

    Node* searchByNamePublic(TName name) {
        return searchByName(root, name);
    }

    Node* searchByNumberPublic(TNumber number) {
        return searchByNumber(root, number);
    }

    bool editByNumber(TNumber oldNumber, TName newName, TNumber newNumber) {
        Node* target = searchByNumber(root, oldNumber);
        if (!target) return false;

        if (oldNumber == newNumber) {
            target->name = newName;
            return true;
        }

        root = remove(root, oldNumber);
        if (root == nullptr) {
            root = insert(root, newName, newNumber);
            return root != nullptr;
        }

        Node* result = insert(root, newName, newNumber);
        return result != nullptr;
    }

    bool editByName(TName oldName, TName newName, TNumber newNumber) {
        Node* target = searchByName(root, oldName);
        if (!target) return false;

        TNumber oldNumber = target->number;

        root = remove(root, oldNumber);

        if (root == nullptr) {
            root = insert(root, newName, newNumber);
            return root != nullptr;
        }

        Node* result = insert(root, newName, newNumber);
        return result != nullptr;
    }

    void clearAll() {
        clear(root);
        root = nullptr;
    }

    void print() {
        print(root);
    }

    void saveFile() {
        ofstream out(filePath);
        if (!out) {
            return;
        }
        saveToFile(root, out);
        out.close();
    }

    void loadFile() {
        ifstream in(filePath);
        if (!in) {
            return;
        }

        string line;
        while (getline(in, line)) {
            int pos = line.find("|");
            if (pos == -1) continue;

            string name = line.substr(0, pos);
            string num = line.substr(pos + 1);

            insert(name, num);
        }
        in.close();
    }
};
