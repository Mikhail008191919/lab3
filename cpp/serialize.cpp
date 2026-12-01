#include "serialize.h"
#include <cstdint>
#include <fstream>
#include <limits>
#include <stdexcept>
using namespace std;
namespace {
constexpr uint32_t maxItems = 1000000;
void put32(ostream &out, uint32_t n) {
    for (unsigned i = 0; i < 4; ++i)
        out.put(static_cast<char>((n >> (8 * i)) & 255));
}
uint32_t get32(istream &in) {
    uint32_t n = 0;
    for (unsigned i = 0; i < 4; ++i) {
        int b = in.get();
        if (b == EOF)
            throw runtime_error("Truncated binary file");
        n |= static_cast<uint32_t>(b) << (8 * i);
    }
    return n;
}
} // namespace
void ser::write(const string &path, const string &type, const vector<int> &data, bool binary) {
    if (data.size() > maxItems)
        throw runtime_error("Too many elements");
    ofstream out(path, ios::binary);
    if (!out)
        throw runtime_error("Cannot open output file");
    out << "LR3/1 " << type << '\n';
    if (binary) {
        put32(out, static_cast<uint32_t>(data.size()));
        for (int v : data)
            put32(out, static_cast<uint32_t>(v));
    } else {
        out << data.size() << '\n';
        for (int v : data)
            out << v << '\n';
    }
    out.close();
    if (!out)
        throw runtime_error("Write failed");
}
vector<int> ser::read(const string &path, const string &type, bool binary) {
    ifstream in(path, ios::binary);
    if (!in)
        throw runtime_error("Cannot open input file");
    string header;
    getline(in, header);
    if (header != "LR3/1 " + type)
        throw runtime_error("Wrong type or version");
    uint64_t count = 0;
    if (binary)
        count = get32(in);
    else if (!(in >> count))
        throw runtime_error("Invalid size");
    if (count > maxItems)
        throw runtime_error("Too many elements");
    vector<int> data;
    data.reserve(static_cast<size_t>(count));
    for (uint64_t i = 0; i < count; ++i) {
        int64_t v = 0;
        if (binary) {
            uint32_t bits = get32(in);
            v = bits <= 0x7fffffffU ? int64_t(bits) : int64_t(bits) - 4294967296LL;
        } else if (!(in >> v))
            throw runtime_error("Invalid value");
        if (v < numeric_limits<int>::min() || v > numeric_limits<int>::max())
            throw runtime_error("Value overflow");
        data.push_back(static_cast<int>(v));
    }
    if (!binary)
        in >> ws;
    if (in.peek() != EOF)
        throw runtime_error("Trailing data");
    return data;
}

namespace {
constexpr uint64_t maxStringBytes = 16 * 1024 * 1024;
uint64_t readSize(istream &in, bool binary) {
    if (binary)
        return get32(in);
    uint64_t n;
    if (!(in >> n) || in.get() != '\n')
        throw runtime_error("Invalid string size");
    return n;
}
void writeSize(ostream &out, uint32_t n, bool binary) {
    if (binary)
        put32(out, n);
    else
        out << n << '\n';
}
} // namespace
void ser::writeStrings(const string &path, const string &type, const vector<string> &data,
                       bool binary) {
    if (data.size() > maxItems)
        throw runtime_error("Too many elements");
    uint64_t total = 0;
    for (const auto &s : data) {
        total += s.size();
        if (total > maxStringBytes)
            throw runtime_error("Strings too large");
    }
    ofstream out(path, ios::binary);
    if (!out)
        throw runtime_error("Cannot open output file");
    out << "LR3S/1 " << type << '\n';
    writeSize(out, static_cast<uint32_t>(data.size()), binary);
    for (const auto &s : data) {
        writeSize(out, static_cast<uint32_t>(s.size()), binary);
        out.write(s.data(), static_cast<streamsize>(s.size()));
        if (!binary)
            out.put('\n');
    }
    out.close();
    if (!out)
        throw runtime_error("Write failed");
}
vector<string> ser::readStrings(const string &path, const string &type, bool binary) {
    ifstream in(path, ios::binary);
    if (!in)
        throw runtime_error("Cannot open input file");
    string header;
    getline(in, header);
    if (header != "LR3S/1 " + type)
        throw runtime_error("Wrong type or version");
    uint64_t count = readSize(in, binary);
    if (count > maxItems)
        throw runtime_error("Too many elements");
    vector<string> data;
    uint64_t total = 0;
    for (uint64_t i = 0; i < count; ++i) {
        uint64_t size = readSize(in, binary);
        if (size > maxStringBytes - total)
            throw runtime_error("Strings too large");
        total += size;
        string s(static_cast<size_t>(size), '\0');
        if (!in.read(s.data(), static_cast<streamsize>(size)))
            throw runtime_error("Truncated string");
        if (!binary && in.get() != '\n')
            throw runtime_error("Missing string delimiter");
        data.push_back(std::move(s));
    }
    if (in.peek() != EOF)
        throw runtime_error("Trailing data");
    return data;
}
