#include "doubly_list.h"
#include <iostream>
using namespace std;

// Двусвязный список
DoublyList::DoublyList() : head(nullptr), tail(nullptr), size(0) {}

DoublyList::~DoublyList() {
    while (head != nullptr) {
        DNode *temp = head;
        head = head->next;
        delete temp;
    }
}

void DoublyList::pushFront(const std::string &value) {
    DNode *node = new DNode(value);
    if (head == nullptr)
        head = tail = node;
    else {
        node->next = head;
        head->prev = node;
        head = node;
    }
    size++;
}

void DoublyList::pushBack(const std::string &value) {
    DNode *node = new DNode(value);
    if (tail == nullptr)
        head = tail = node;
    else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    size++;
}

bool DoublyList::insertBefore(const std::string &target, const std::string &value) {
    DNode *cur = head;
    while (cur != nullptr && cur->value != target)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    if (cur == head) {
        pushFront(value);
        return true;
    }
    DNode *node = new DNode(value);
    node->prev = cur->prev;
    node->next = cur;
    cur->prev->next = node;
    cur->prev = node;
    size++;
    return true;
}

bool DoublyList::insertAfter(const std::string &target, const std::string &value) {
    DNode *cur = head;
    while (cur != nullptr && cur->value != target)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    if (cur == tail) {
        pushBack(value);
        return true;
    }
    DNode *node = new DNode(value);
    node->next = cur->next;
    node->prev = cur;
    cur->next->prev = node;
    cur->next = node;
    size++;
    return true;
}

bool DoublyList::popFront() {
    if (head == nullptr)
        return false;
    DNode *temp = head;
    head = head->next;
    if (head != nullptr)
        head->prev = nullptr;
    else
        tail = nullptr;
    delete temp;
    size--;
    return true;
}

bool DoublyList::popBack() {
    if (tail == nullptr)
        return false;
    DNode *temp = tail;
    tail = tail->prev;
    if (tail != nullptr)
        tail->next = nullptr;
    else
        head = nullptr;
    delete temp;
    size--;
    return true;
}

bool DoublyList::eraseBefore(const std::string &target) {
    DNode *cur = head;
    while (cur != nullptr && cur->value != target)
        cur = cur->next;
    if (cur == nullptr || cur == head)
        return false;
    DNode *victim = cur->prev;
    if (victim == head)
        return popFront();
    victim->prev->next = cur;
    cur->prev = victim->prev;
    delete victim;
    size--;
    return true;
}

bool DoublyList::eraseAfter(const std::string &target) {
    DNode *cur = head;
    while (cur != nullptr && cur->value != target)
        cur = cur->next;
    if (cur == nullptr || cur == tail)
        return false;
    DNode *victim = cur->next;
    if (victim == tail)
        return popBack();
    cur->next = victim->next;
    victim->next->prev = cur;
    delete victim;
    size--;
    return true;
}

bool DoublyList::removeValue(const std::string &value) {
    DNode *cur = head;
    while (cur != nullptr && cur->value != value)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    if (cur == head)
        return popFront();
    if (cur == tail)
        return popBack();
    cur->prev->next = cur->next;
    cur->next->prev = cur->prev;
    delete cur;
    size--;
    return true;
}

bool DoublyList::contains(const std::string &value) const {
    DNode *cur = head;
    while (cur != nullptr) {
        if (cur->value == value)
            return true;
        cur = cur->next;
    }
    return false;
}

bool DoublyList::get(int index, std::string &value) const {
    if (index < 0 || index >= size)
        return false;
    DNode *cur;
    if (index < size / 2) {
        cur = head;
        for (int i = 0; i < index; i++)
            cur = cur->next;
    } else {
        cur = tail;
        for (int i = size - 1; i > index; i--)
            cur = cur->prev;
    }
    value = cur->value;
    return true;
}

int DoublyList::length() const {
    return size;
}

void DoublyList::print() const {
    cout << "[";
    DNode *cur = head;
    while (cur != nullptr) {
        cout << cur->value;
        if (cur->next != nullptr)
            cout << ", ";
        cur = cur->next;
    }
    cout << "]\n";
}

void DoublyList::printReverse() const {
    cout << "[";
    DNode *cur = tail;
    while (cur != nullptr) {
        cout << cur->value;
        if (cur->prev != nullptr)
            cout << ", ";
        cur = cur->prev;
    }
    cout << "]\n";
}

#include "serialize.h"
#include <utility>

std::vector<std::string> DoublyList::values() const {
    std::vector<std::string> out;
    for (auto *n = head; n; n = n->next)
        out.push_back(n->value);
    return out;
}

void DoublyList::swap(DoublyList &other) noexcept {
    std::swap(head, other.head);
    std::swap(tail, other.tail);
    std::swap(size, other.size);
}

void DoublyList::save(const std::string &path, bool binary) const {
    ser::writeStrings(path, "DoublyList", values(), binary);
}

void DoublyList::load(const std::string &path, bool binary) {
    auto data = ser::readStrings(path, "DoublyList", binary);
    DoublyList temp;
    for (const std::string &v : data)
        temp.pushBack(v);
    swap(temp);
}
