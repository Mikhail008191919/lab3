#include "tree.h"
#include <iostream>
#include <queue>
using namespace std;

// Полное бинарное дерево
Tree::Tree() : root(nullptr) {}

Tree::~Tree() {
    clear(root);
}

void Tree::clear(Node *node) {
    if (node == nullptr)
        return;
    clear(node->left);
    clear(node->right);
    delete node;
}

void Tree::insert(int value) {
    Node *newNode = new Node(value);
    if (root == nullptr) {
        root = newNode;
        return;
    }

    queue<Node *> q;
    q.push(root);
    while (!q.empty()) {
        Node *current = q.front();
        q.pop();

        if (current->left == nullptr) {
            current->left = newNode;
            return;
        }
        q.push(current->left);

        if (current->right == nullptr) {
            current->right = newNode;
            return;
        }
        q.push(current->right);
    }
}

bool Tree::search(int value) const {
    if (root == nullptr)
        return false;
    queue<Node *> q;
    q.push(root);

    while (!q.empty()) {
        Node *current = q.front();
        q.pop();
        if (current->value == value)
            return true;
        if (current->left != nullptr)
            q.push(current->left);
        if (current->right != nullptr)
            q.push(current->right);
    }
    return false;
}

bool Tree::isComplete() const {
    if (root == nullptr)
        return true;

    queue<Node *> q;
    q.push(root);
    bool gap = false;

    while (!q.empty()) {
        Node *current = q.front();
        q.pop();

        if (current->left != nullptr) {
            if (gap)
                return false;
            q.push(current->left);
        } else {
            gap = true;
        }

        if (current->right != nullptr) {
            if (gap)
                return false;
            q.push(current->right);
        } else {
            gap = true;
        }
    }
    return true;
}

void Tree::print() const {
    if (root == nullptr) {
        cout << "Tree is empty\n";
        return;
    }

    queue<Node *> q;
    q.push(root);
    while (!q.empty()) {
        Node *current = q.front();
        q.pop();
        cout << current->value << " ";
        if (current->left != nullptr)
            q.push(current->left);
        if (current->right != nullptr)
            q.push(current->right);
    }
    cout << "\n";
}

#include "serialize.h"
#include <utility>

std::vector<int> Tree::values() const {
    std::vector<int> out;
    std::queue<Node *> q;
    if (root)
        q.push(root);
    while (!q.empty()) {
        auto *n = q.front();
        q.pop();
        out.push_back(n->value);
        if (n->left)
            q.push(n->left);
        if (n->right)
            q.push(n->right);
    }
    return out;
}

void Tree::swap(Tree &other) noexcept {
    std::swap(root, other.root);
}

void Tree::save(const std::string &path, bool binary) const {
    ser::write(path, "Tree", values(), binary);
}

void Tree::load(const std::string &path, bool binary) {
    auto data = ser::read(path, "Tree", binary);
    Tree temp;
    for (int v : data)
        temp.insert(v);
    swap(temp);
}
