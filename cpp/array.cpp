#include "array.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
using namespace std;

// Динамический массив из первой лабораторной
StringArray::StringArray() : data(new std::string[4]), size(0), capacity(4) {}
StringArray::~StringArray() {
    delete[] data;
}
void StringArray::grow() {
    if (capacity > std::numeric_limits<int>::max() / 2)
        throw std::length_error("Array capacity");
    int nextCapacity = capacity * 2;
    std::string *temp = new std::string[nextCapacity];
    for (int i = 0; i < size; i++)
        temp[i].swap(data[i]);
    delete[] data;
    data = temp;
    capacity = nextCapacity;
}
void StringArray::pushBack(std::string value) {
    if (size == capacity)
        grow();
    data[size] = std::move(value);
    size++;
}
bool StringArray::insert(int index, std::string value) {
    if (index < 0 || index > size)
        return false;
    if (size == capacity)
        grow();
    for (int i = size; i > index; i--)
        data[i] = std::move(data[i - 1]);
    data[index] = std::move(value);
    size++;
    return true;
}
bool StringArray::get(int index, std::string &value) const {
    if (index < 0 || index >= size)
        return false;
    value = data[index];
    return true;
}
bool StringArray::set(int index, std::string value) {
    if (index < 0 || index >= size)
        return false;
    data[index] = std::move(value);
    return true;
}
bool StringArray::remove(int index) {
    if (index < 0 || index >= size)
        return false;
    for (int i = index; i < size - 1; i++)
        data[i] = std::move(data[i + 1]);
    size--;
    data[size].clear();
    return true;
}
int StringArray::length() const {
    return size;
}
void StringArray::print() const {
    cout << "[";
    for (int i = 0; i < size; i++) {
        cout << data[i];
        if (i < size - 1)
            cout << ", ";
    }
    cout << "]\n";
}

#include "serialize.h"
#include <utility>

std::vector<std::string> StringArray::values() const {
    return std::vector<std::string>(data, data + size);
}

void StringArray::swap(StringArray &other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
}

void StringArray::save(const std::string &path, bool binary) const {
    ser::writeStrings(path, "StringArray", values(), binary);
}

void StringArray::load(const std::string &path, bool binary) {
    auto data = ser::readStrings(path, "StringArray", binary);
    StringArray temp;
    for (const std::string &v : data)
        temp.pushBack(v);
    swap(temp);
}
