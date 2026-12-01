#include "singly_list.h"
#include <iostream>
using namespace std;

// Односвязный список из первой лабораторной
SinglyList::SinglyList() : head(nullptr), tail(nullptr), size(0) {}
SinglyList::~SinglyList() {
    while (head != nullptr) {
        SNode *temp = head;
        head = head->next;
        delete temp;
    }
}
void SinglyList::pushFront(const std::string &value) {
    SNode *node = new SNode(value);
    node->next = head;
    head = node;
    if (tail == nullptr)
        tail = node;
    size++;
}
void SinglyList::pushBack(const std::string &value) {
    SNode *node = new SNode(value);
    if (tail == nullptr)
        head = tail = node;
    else {
        tail->next = node;
        tail = node;
    }
    size++;
}
bool SinglyList::insertBefore(const std::string &target, const std::string &value) {
    if (head == nullptr)
        return false;
    if (head->value == target) {
        pushFront(value);
        return true;
    }
    SNode *prev = head;
    SNode *cur = head->next;
    while (cur != nullptr && cur->value != target) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr)
        return false;
    SNode *node = new SNode(value);
    prev->next = node;
    node->next = cur;
    size++;
    return true;
}
bool SinglyList::insertAfter(const std::string &target, const std::string &value) {
    SNode *cur = head;
    while (cur != nullptr && cur->value != target)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    SNode *node = new SNode(value);
    node->next = cur->next;
    cur->next = node;
    if (tail == cur)
        tail = node;
    size++;
    return true;
}
bool SinglyList::popFront() {
    if (head == nullptr)
        return false;
    SNode *temp = head;
    head = head->next;
    delete temp;
    size--;
    if (head == nullptr)
        tail = nullptr;
    return true;
}
bool SinglyList::popBack() {
    if (tail == nullptr)
        return false;
    if (head == tail)
        return popFront();
    SNode *cur = head;
    while (cur->next != tail)
        cur = cur->next;
    delete tail;
    tail = cur;
    tail->next = nullptr;
    size--;
    return true;
}
bool SinglyList::eraseBefore(const std::string &target) {
    if (head == nullptr || head->value == target)
        return false;
    SNode *prevPrev = nullptr;
    SNode *prev = head;
    SNode *cur = head->next;
    while (cur != nullptr && cur->value != target) {
        prevPrev = prev;
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr)
        return false;
    if (prevPrev == nullptr)
        return popFront();
    prevPrev->next = cur;
    delete prev;
    size--;
    return true;
}
bool SinglyList::eraseAfter(const std::string &target) {
    SNode *cur = head;
    while (cur != nullptr && cur->value != target)
        cur = cur->next;
    if (cur == nullptr || cur->next == nullptr)
        return false;
    SNode *temp = cur->next;
    cur->next = temp->next;
    if (tail == temp)
        tail = cur;
    delete temp;
    size--;
    return true;
}
bool SinglyList::removeValue(const std::string &value) {
    if (head == nullptr)
        return false;
    if (head->value == value)
        return popFront();
    SNode *prev = head;
    SNode *cur = head->next;
    while (cur != nullptr && cur->value != value) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr)
        return false;
    prev->next = cur->next;
    if (tail == cur)
        tail = prev;
    delete cur;
    size--;
    return true;
}
bool SinglyList::contains(const std::string &value) const {
    SNode *cur = head;
    while (cur != nullptr) {
        if (cur->value == value)
            return true;
        cur = cur->next;
    }
    return false;
}
bool SinglyList::get(int index, std::string &value) const {
    if (index < 0 || index >= size)
        return false;
    SNode *cur = head;
    for (int i = 0; i < index; i++)
        cur = cur->next;
    value = cur->value;
    return true;
}
int SinglyList::length() const {
    return size;
}
void SinglyList::print() const {
    cout << "[";
    SNode *cur = head;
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

std::vector<std::string> SinglyList::values() const {
    std::vector<std::string> out;
    for (auto *n = head; n; n = n->next)
        out.push_back(n->value);
    return out;
}

void SinglyList::swap(SinglyList &other) noexcept {
    std::swap(head, other.head);
    std::swap(tail, other.tail);
    std::swap(size, other.size);
}

void SinglyList::save(const std::string &path, bool binary) const {
    ser::writeStrings(path, "SinglyList", values(), binary);
}

void SinglyList::load(const std::string &path, bool binary) {
    auto data = ser::readStrings(path, "SinglyList", binary);
    SinglyList temp;
    for (const std::string &v : data)
        temp.pushBack(v);
    swap(temp);
}
