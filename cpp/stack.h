#pragma once
#include <string>
#include <vector>

struct StackNode {
    std::string value;
    StackNode *next;
    StackNode(const std::string &v) : value(v), next(nullptr) {}
};

class StackDS {
  private:
    StackNode *top;

  public:
    StackDS();
    ~StackDS();
    std::vector<std::string> values() const;
    void swap(StackDS &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
    StackDS(const StackDS &) = delete;
    StackDS &operator=(const StackDS &) = delete;
    void push(const std::string &value);
    bool pop(std::string &value);
    bool empty() const;
    void print() const;
};
