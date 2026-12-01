#include "array.h"
#include "doubly_list.h"
#include "hash.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"
#include "tree.h"
#include <climits>
#include <filesystem>
#include <iostream>
#include <stdexcept>
using namespace std;
template <class T, class Add, class V>
void check(const string &name, const string &mode, const string &input, const string &output,
           Add add, const vector<V> &samples) {
    T expected;
    for (const auto &v : samples)
        add(expected, v);
    for (bool bin : {false, true}) {
        string filename = name + (bin ? ".bin" : ".txt");
        if (mode == "write")
            expected.save(output + "/" + filename, bin);
        else {
            T actual;
            actual.load(input + "/" + filename, bin);
            if (actual.values() != expected.values())
                throw runtime_error("Mismatch: " + name);
            actual.save(output + "/" + filename, bin);
        }
    }
}
int main(int argc, char **argv) {
    if (argc != 4)
        return 2;
    string mode = argv[1], input = argv[2], output = argv[3];
    filesystem::create_directories(output);
    const vector<int> numbers{INT_MIN, 0, INT_MAX, -8};
    const vector<string> strings{
        "", "два слова", "quote\"slash\\", "line\nnext", string("nul\0byte", 8), "123"};
    try {
        check<StringArray>(
            "StringArray", mode, input, output, [](auto &a, const string &v) { a.pushBack(v); },
            strings);
        check<SinglyList>(
            "SinglyList", mode, input, output, [](auto &a, const string &v) { a.pushBack(v); },
            strings);
        check<DoublyList>(
            "DoublyList", mode, input, output, [](auto &a, const string &v) { a.pushBack(v); },
            strings);
        check<StackDS>(
            "StackDS", mode, input, output, [](auto &a, const string &v) { a.push(v); }, strings);
        check<QueueDS>(
            "QueueDS", mode, input, output, [](auto &a, const string &v) { a.push(v); }, strings);
        check<Tree>("Tree", mode, input, output, [](auto &a, int v) { a.insert(v); }, numbers);
        check<ChainTable>(
            "ChainTable", mode, input, output, [](auto &a, int v) { a.add(v); }, numbers);
        check<Cuckoo>("Cuckoo", mode, input, output, [](auto &a, int v) { a.add(v); }, numbers);
        cout << "C++: 8 structures x 2 formats OK\n";
    } catch (const exception &e) {
        cerr << e.what() << '\n';
        return 1;
    }
}
