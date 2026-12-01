#pragma once
#include <string>
#include <vector>

struct QueueNode {
    std::string value;
    QueueNode *next;
    QueueNode(const std::string &v) : value(v), next(nullptr) {}
};

class QueueDS {
  private:
    QueueNode *head;
    QueueNode *tail;

  public:
    QueueDS();
    ~QueueDS();
    std::vector<std::string> values() const;
    void swap(QueueDS &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
    QueueDS(const QueueDS &) = delete;
    QueueDS &operator=(const QueueDS &) = delete;
    void push(const std::string &value);
    bool pop(std::string &value);
    bool empty() const;
    void print() const;
};
