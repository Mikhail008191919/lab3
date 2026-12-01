#include "stack.h"
#include <iostream>
using namespace std;

// Стек из первой лабораторной
StackDS::StackDS() : top(nullptr) {}
StackDS::~StackDS() {
    while (top != nullptr) {
        StackNode *temp = top;
        top = top->next;
        delete temp;
    }
}
void StackDS::push(const std::string &value) {
    StackNode *node = new StackNode(value);
    node->next = top;
    top = node;
}
bool StackDS::pop(std::string &value) {
    if (top == nullptr)
        return false;
    StackNode *temp = top;
    value = temp->value;
    top = top->next;
    delete temp;
    return true;
}
bool StackDS::empty() const {
    return top == nullptr;
}
void StackDS::print() const {
    cout << "[";
    StackNode *cur = top;
    while (cur != nullptr) {
        cout << cur->value;
        if (cur->next != nullptr)
            cout << ", ";
        cur = cur->next;
    }
    cout << "]\n";
}

#include "serialize.h"
#include <utility>

std::vector<std::string> StackDS::values() const {
    std::vector<std::string> out;
    for (auto *n = top; n; n = n->next)
        out.push_back(n->value);
    return out;
}

void StackDS::swap(StackDS &other) noexcept {
    std::swap(top, other.top);
}

void StackDS::save(const std::string &path, bool binary) const {
    ser::writeStrings(path, "StackDS", values(), binary);
}

void StackDS::load(const std::string &path, bool binary) {
    auto data = ser::readStrings(path, "StackDS", binary);
    StackDS temp;
    for (auto it = data.rbegin(); it != data.rend(); ++it)
        temp.push(*it);
    swap(temp);
}
