#include "queue.h"
#include <iostream>
using namespace std;

// Очередь
QueueDS::QueueDS() : head(nullptr), tail(nullptr) {}

QueueDS::~QueueDS() {
    while (head != nullptr) {
        QueueNode *temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

void QueueDS::push(const std::string &value) {
    QueueNode *node = new QueueNode(value);
    if (tail == nullptr)
        head = tail = node;
    else {
        tail->next = node;
        tail = node;
    }
}

bool QueueDS::pop(std::string &value) {
    if (head == nullptr)
        return false;
    QueueNode *temp = head;
    value = temp->value;
    head = head->next;
    if (head == nullptr)
        tail = nullptr;
    delete temp;
    return true;
}

bool QueueDS::empty() const {
    return head == nullptr;
}

void QueueDS::print() const {
    cout << "[";
    QueueNode *cur = head;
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

std::vector<std::string> QueueDS::values() const {
    std::vector<std::string> out;
    for (auto *n = head; n; n = n->next)
        out.push_back(n->value);
    return out;
}

void QueueDS::swap(QueueDS &other) noexcept {
    std::swap(head, other.head);
    std::swap(tail, other.tail);
}

void QueueDS::save(const std::string &path, bool binary) const {
    ser::writeStrings(path, "QueueDS", values(), binary);
}

void QueueDS::load(const std::string &path, bool binary) {
    auto data = ser::readStrings(path, "QueueDS", binary);
    QueueDS temp;
    for (const std::string &v : data)
        temp.push(v);
    swap(temp);
}
