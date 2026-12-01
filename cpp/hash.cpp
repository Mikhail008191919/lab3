#include "hash.h"
#include "serialize.h"
#include <algorithm>
#include <stdexcept>
#include <utility>
using namespace std;
uint64_t magnitude(int64_t number) {
    if (number >= 0)
        return static_cast<uint64_t>(number);
    return static_cast<uint64_t>(-(number + 1)) + 1;
}

uint64_t fold(int64_t number) {
    uint64_t rest = magnitude(number);
    uint64_t sum = 0;
    do {
        sum += rest % 1000;
        rest /= 1000;
    } while (rest > 0);
    return sum;
}

ChainTable::ChainTable(int size) : buckets(nullptr), capacity(size) {
    if (size <= 0 || size > 1000000)
        throw invalid_argument("Invalid capacity");
    buckets = new Entry *[size] {};
}
ChainTable::~ChainTable() {
    for (int i = 0; i < capacity; ++i) {
        while (buckets[i]) {
            Entry *old = buckets[i];
            buckets[i] = old->next;
            delete old;
        }
    }
    delete[] buckets;
}
bool ChainTable::has(int key) const {
    for (Entry *p = buckets[fold(key) % capacity]; p; p = p->next)
        if (p->key == key)
            return true;
    return false;
}
void ChainTable::add(int key) {
    if (has(key))
        return;
    auto &head = buckets[fold(key) % capacity];
    head = new Entry{key, head};
}
bool ChainTable::remove(int key) {
    Entry **link = &buckets[fold(key) % capacity];
    while (*link) {
        if ((*link)->key == key) {
            Entry *old = *link;
            *link = old->next;
            delete old;
            return true;
        }
        link = &(*link)->next;
    }
    return false;
}
vector<int> ChainTable::values() const {
    vector<int> out;
    for (int i = 0; i < capacity; ++i)
        for (Entry *p = buckets[i]; p; p = p->next)
            out.push_back(p->key);
    sort(out.begin(), out.end());
    return out;
}
void ChainTable::swap(ChainTable &other) noexcept {
    std::swap(buckets, other.buckets);
    std::swap(capacity, other.capacity);
}
Cuckoo::Cuckoo(size_t capacity)
    : first(max<size_t>(3, capacity)), second(max<size_t>(3, capacity)) {}

size_t Cuckoo::hash1(int key) const {
    return fold(key) % first.size();
}

size_t Cuckoo::hash2(int key) const {
    uint64_t number = static_cast<uint64_t>(key);
    return (number * 1315423911ULL + (number >> 7) + 7) % second.size();
}

bool Cuckoo::has(int key) const {
    const Cell &a = first[hash1(key)];
    const Cell &b = second[hash2(key)];
    return (a.used && a.key == key) || (b.used && b.key == key);
}

bool Cuckoo::place(int key) {
    // Запоминаем вытеснения, чтобы при цикле вернуть таблицы в исходное состояние.
    vector<Cell *> trail;
    trail.reserve(2 * first.size());
    bool useFirst = true;
    for (size_t attempt = 0; attempt < 2 * first.size(); ++attempt) {
        Cell &cell = useFirst ? first[hash1(key)] : second[hash2(key)];
        if (!cell.used) {
            cell = {key, true};
            return true;
        }
        trail.push_back(&cell);
        std::swap(key, cell.key);
        useFirst = !useFirst;
    }
    for (auto it = trail.rbegin(); it != trail.rend(); ++it)
        std::swap(key, (*it)->key);
    return false;
}

void Cuckoo::rebuild() {
    for (size_t n = first.size() * 2 + 1; n <= 2000001; n = n * 2 + 1) {
        Cuckoo temp(n);
        bool success = true;
        for (int key : keys) {
            if (!temp.place(key)) {
                success = false;
                break;
            }
        }
        if (success) {
            temp.keys = keys;
            swap(temp);
            return;
        }
    }
    throw runtime_error("Cannot rebuild cuckoo table");
}

void Cuckoo::add(int key) {
    if (has(key))
        return;
    keys.push_back(key);
    try {
        if (!place(key))
            rebuild();
    } catch (...) {
        keys.pop_back();
        throw;
    }
}

bool Cuckoo::remove(int key) {
    auto &a = first[hash1(key)];
    auto &b = second[hash2(key)];
    if (a.used && a.key == key)
        a.used = false;
    else if (b.used && b.key == key)
        b.used = false;
    else
        return false;
    keys.erase(find(keys.begin(), keys.end(), key));
    return true;
}
vector<int> Cuckoo::values() const {
    auto out = keys;
    sort(out.begin(), out.end());
    return out;
}
void Cuckoo::swap(Cuckoo &other) noexcept {
    first.swap(other.first);
    second.swap(other.second);
    keys.swap(other.keys);
}
void ChainTable::save(const string &path, bool binary) const {
    ser::write(path, "ChainTable", values(), binary);
}
void ChainTable::load(const string &path, bool binary) {
    auto data = ser::read(path, "ChainTable", binary);
    ChainTable temp;
    for (int v : data)
        temp.add(v);
    swap(temp);
}
void Cuckoo::save(const string &path, bool binary) const {
    ser::write(path, "Cuckoo", values(), binary);
}
void Cuckoo::load(const string &path, bool binary) {
    auto data = ser::read(path, "Cuckoo", binary);
    Cuckoo temp;
    for (int v : data)
        temp.add(v);
    swap(temp);
}
