#pragma once
#include <string>
#include <vector>
struct SNode {
    std::string value;
    SNode *next;
    SNode(const std::string &v) : value(v), next(nullptr) {}
};
class SinglyList {
  private:
    SNode *head;
    SNode *tail;
    int size;

  public:
    SinglyList();
    ~SinglyList();
    std::vector<std::string> values() const;
    void swap(SinglyList &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
    SinglyList(const SinglyList &) = delete;
    SinglyList &operator=(const SinglyList &) = delete;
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

    // Последовательный обход без поиска каждого элемента по индексу.
    template <typename Visitor> void forEach(Visitor visit) const {
        for (SNode *node = head; node != nullptr; node = node->next)
            visit(node->value);
    }
};
