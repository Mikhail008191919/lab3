#pragma once
#include <string>
#include <vector>

struct Node {
    int value;
    Node *left;
    Node *right;

    Node(int v) : value(v), left(nullptr), right(nullptr) {}
};

class Tree {
  private:
    Node *root;

  public:
    Tree();
    ~Tree();
    std::vector<int> values() const;
    void swap(Tree &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
    Tree(const Tree &) = delete;
    Tree &operator=(const Tree &) = delete;

    void insert(int value);
    bool search(int value) const;
    bool isComplete() const;
    void print() const;

  private:
    void clear(Node *node);
};
