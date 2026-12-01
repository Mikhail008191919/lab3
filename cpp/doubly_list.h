#pragma once
#include <string>
#include <vector>

struct DNode {
    std::string value;
    DNode *prev;
    DNode *next;
    DNode(const std::string &v) : value(v), prev(nullptr), next(nullptr) {}
};

class DoublyList {
  private:
    DNode *head;
    DNode *tail;
    int size;

  public:
    DoublyList();
    ~DoublyList();
    std::vector<std::string> values() const;
    void swap(DoublyList &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
    DoublyList(const DoublyList &) = delete;
    DoublyList &operator=(const DoublyList &) = delete;

    void pushFront(const std::string &value);
    void pushBack(const std::string &value);
    bool insertBefore(const std::string &target, const std::string &value);
    bool insertAfter(const std::string &target, const std::string &value);
    bool popFront();
    bool popBack();
    bool eraseBefore(const std::string &target);
    bool eraseAfter(const std::string &target);
    bool removeValue(const std::string &value);
    bool contains(const std::string &value) const;
    bool get(int index, std::string &value) const;
    int length() const;
    void print() const;
    void printReverse() const;
};
