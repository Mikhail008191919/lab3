#pragma once
#include <string>
#include <vector>
class StringArray {
  private:
    std::string *data;
    int size;
    int capacity;
    void grow();

  public:
    StringArray();
    ~StringArray();
    std::vector<std::string> values() const;
    void swap(StringArray &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
    StringArray(const StringArray &) = delete;
    StringArray &operator=(const StringArray &) = delete;
    void pushBack(std::string value);
    bool insert(int index, std::string value);
    bool get(int index, std::string &value) const;
    bool set(int index, std::string value);
    bool remove(int index);
    int length() const;
    void print() const;
};
