#pragma once
#include <cstdint>
#include <string>
#include <vector>
uint64_t magnitude(int64_t number);
uint64_t fold(int64_t number);
class ChainTable {
  private:
    struct Entry {
        int key;
        Entry *next;
    };
    Entry **buckets;
    int capacity;

  public:
    explicit ChainTable(int size = 17);
    ~ChainTable();
    ChainTable(const ChainTable &) = delete;
    ChainTable &operator=(const ChainTable &) = delete;
    bool has(int key) const;
    void add(int key);
    bool remove(int key);
    std::vector<int> values() const;
    void swap(ChainTable &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
};
class Cuckoo {
  private:
    struct Cell {
        int key = 0;
        bool used = false;
    };
    std::vector<Cell> first, second;
    std::vector<int> keys;
    size_t hash1(int key) const;
    size_t hash2(int key) const;
    bool place(int key);
    void rebuild();

  public:
    explicit Cuckoo(size_t capacity = 17);
    bool has(int key) const;
    void add(int key);
    bool remove(int key);
    std::vector<int> values() const;
    void swap(Cuckoo &other) noexcept;
    void save(const std::string &path, bool binary = false) const;
    void load(const std::string &path, bool binary = false);
};
