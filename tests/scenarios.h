#pragma once
#include "array.h"
#include "doubly_list.h"
#include "hash.h"
#include "queue.h"
#include "serialize.h"
#include "singly_list.h"
#include "stack.h"
#include "tree.h"
#include <algorithm>
#include <climits>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <vector>
using namespace std;

// Восстанавливает cout даже при исключении из теста.
class CaptureOutput {
    ostringstream stream;
    streambuf *previous;

  public:
    CaptureOutput() : previous(cout.rdbuf(stream.rdbuf())) {}
    ~CaptureOutput() {
        cout.rdbuf(previous);
    }
    string str() const {
        return stream.str();
    }
};
template <class F> static string outputOf(F action) {
    CaptureOutput capture;
    action();
    return capture.str();
}
static void reverseScenario() {
    DoublyList a;
    CHECK(outputOf([&] { a.printReverse(); }) == "[]\n");
    a.pushBack("1");
    CHECK(outputOf([&] { a.printReverse(); }) == "[1]\n");
    a.pushBack("2");
    a.pushBack("-3");
    CHECK(outputOf([&] { a.printReverse(); }) == "[-3, 2, 1]\n");
    CHECK(a.values() == (vector<string>{"1", "2", "-3"}));
}
static void outputScenario() {
    StringArray a;
    SinglyList s;
    DoublyList d;
    StackDS st;
    QueueDS q;
    Tree t;
    CHECK(outputOf([&] { a.print(); }) == "[]\n");
    CHECK(outputOf([&] { s.print(); }) == "[]\n");
    CHECK(outputOf([&] { d.print(); }) == "[]\n");
    CHECK(outputOf([&] { st.print(); }) == "[]\n");
    CHECK(outputOf([&] { q.print(); }) == "[]\n");
    CHECK(outputOf([&] { t.print(); }) == "Tree is empty\n");
    for (int v : {10, -20, 30}) {
        a.pushBack(to_string(v));
        s.pushBack(to_string(v));
        d.pushBack(to_string(v));
        st.push(to_string(v));
        q.push(to_string(v));
        t.insert(v);
    }
    CHECK(outputOf([&] { a.print(); }) == "[10, -20, 30]\n");
    CHECK(outputOf([&] { s.print(); }) == "[10, -20, 30]\n");
    CHECK(outputOf([&] { d.print(); }) == "[10, -20, 30]\n");
    CHECK(outputOf([&] { st.print(); }) == "[30, -20, 10]\n");
    CHECK(outputOf([&] { q.print(); }) == "[10, -20, 30]\n");
    CHECK(outputOf([&] { t.print(); }) == "10 -20 30 \n");
}
// Один набор сценариев выполняется каждым из трёх фреймворков.
static void arrayScenario() {
    StringArray a;
    string v = "91";
    CHECK(a.length() == 0);
    CHECK(!a.get(0, v));
    CHECK(v == "91");
    CHECK(!a.set(0, "3"));
    CHECK(!a.remove(-1));
    CHECK(!a.insert(1, "2"));
    for (int i = 0; i < 80; ++i)
        a.pushBack(to_string(i));
    CHECK(a.length() == 80);
    CHECK(a.get(79, v));
    CHECK(v == "79");
    CHECK(a.insert(0, "-5"));
    CHECK(a.insert(81, "123"));
    CHECK(a.set(1, "42"));
    CHECK(a.get(0, v));
    CHECK(v == "-5");
    CHECK(a.remove(0));
    CHECK(a.get(0, v));
    CHECK(v == "42");
    CHECK(!a.get(1000, v));
    CHECK(!a.set(-1, "0"));
    CHECK(!a.remove(1000));
    CHECK(!a.insert(-1, "0"));
    StringArray b;
    b.pushBack("777");
    a.swap(b);
    CHECK(a.values() == vector<string>{"777"});
    CHECK(b.length() == 81);
    a.swap(a);
    CHECK(a.length() == 1);
    StringArray empty;
    StringArray insertGrow;
    for (int i = 0; i < 20; ++i)
        CHECK(insertGrow.insert(0, to_string(i)));
}
static void arrayRandom() {
    StringArray a;
    vector<string> expected;
    mt19937 rng(123);
    for (int k = 0; k < 1500; ++k) {
        int at = static_cast<int>(rng() % (expected.size() + 1));
        string value = to_string(static_cast<int>(rng() % 1000));
        if (rng() % 2 == 0) {
            CHECK(a.insert(at, value));
            expected.insert(expected.begin() + at, value);
        } else if (at < static_cast<int>(expected.size())) {
            CHECK(a.remove(at));
            expected.erase(expected.begin() + at);
        }
        CHECK(a.values() == expected);
    }
}
template <class L> static void listScenario() {
    L a;
    string v = "0";
    CHECK(!a.popFront());
    CHECK(!a.popBack());
    CHECK(!a.removeValue("1"));
    CHECK(!a.insertBefore("1", "2"));
    CHECK(!a.insertAfter("1", "2"));
    CHECK(!a.eraseBefore("1"));
    CHECK(!a.eraseAfter("1"));
    CHECK(!a.get(0, v));
    a.pushFront("2");
    a.pushFront("1");
    a.pushBack("3");
    a.pushBack("4");
    CHECK(a.length() == 4);
    CHECK(a.get(2, v));
    CHECK(v == "3");
    CHECK(!a.get(-1, v));
    CHECK(!a.get(4, v));
    CHECK(a.contains("4"));
    CHECK(!a.contains("99"));
    CHECK(a.insertBefore("1", "0"));
    CHECK(a.insertBefore("3", "20"));
    CHECK(a.insertAfter("4", "5"));
    CHECK(a.insertAfter("2", "10"));
    CHECK(!a.insertBefore("99", "1"));
    CHECK(!a.insertAfter("99", "1"));
    CHECK(!a.eraseBefore("0"));
    CHECK(!a.eraseBefore("99"));
    CHECK(!a.eraseAfter("5"));
    CHECK(!a.eraseAfter("99"));
    CHECK(a.eraseBefore("1"));
    CHECK(a.eraseBefore("3"));
    CHECK(a.eraseAfter("4"));
    CHECK(a.eraseAfter("2"));
    CHECK(a.values() == (vector<string>{"1", "2", "3", "4"}));
    CHECK(a.removeValue("1"));
    CHECK(a.removeValue("4"));
    CHECK(!a.removeValue("99"));
    CHECK(a.popBack());
    CHECK(a.popFront());
    CHECK(a.length() == 0);
    a.pushBack("8");
    CHECK(a.popBack());
    a.pushFront("9");
    CHECK(a.removeValue("9"));
    a.pushBack("1");
    a.pushBack("2");
    a.pushBack("3");
    a.pushBack("4");
    CHECK(a.removeValue("3"));
    CHECK(a.popBack());
    L b;
    b.pushBack("88");
    a.swap(b);
    CHECK(a.values() == vector<string>{"88"});
}
template <class L> static void listRandom() {
    L a;
    vector<string> ref;
    mt19937 rng(321);
    for (int k = 0; k < 1000; ++k) {
        string v = to_string(static_cast<int>(rng() % 20));
        switch (rng() % 5) {
        case 0:
            a.pushFront(v);
            ref.insert(ref.begin(), v);
            break;
        case 1:
            a.pushBack(v);
            ref.push_back(v);
            break;
        case 2:
            CHECK(a.popBack() == !ref.empty());
            if (!ref.empty())
                ref.pop_back();
            break;
        case 3:
            CHECK(a.popFront() == !ref.empty());
            if (!ref.empty())
                ref.erase(ref.begin());
            break;
        default: {
            auto it = find(ref.begin(), ref.end(), v);
            CHECK(a.removeValue(v) == (it != ref.end()));
            if (it != ref.end())
                ref.erase(it);
        }
        }
        CHECK(a.values() == ref);
    }
}
static void stackScenario() {
    StackDS a;
    string v = "9";
    CHECK(a.empty());
    CHECK(!a.pop(v));
    CHECK(v == "9");
    for (int i = 0; i < 100; ++i)
        a.push(to_string(i));
    CHECK(!a.empty());
    for (int i = 99; i >= 0; --i) {
        CHECK(a.pop(v));
        CHECK(v == to_string(i));
    }
    CHECK(a.empty());
    CHECK(!a.pop(v));
    a.push("7");
    CHECK(a.pop(v));
    CHECK(v == "7");
}
static void queueScenario() {
    QueueDS a;
    string v = "9";
    CHECK(a.empty());
    CHECK(!a.pop(v));
    CHECK(v == "9");
    for (int i = 0; i < 100; ++i)
        a.push(to_string(i));
    CHECK(!a.empty());
    for (int i = 0; i < 100; ++i) {
        CHECK(a.pop(v));
        CHECK(v == to_string(i));
    }
    CHECK(a.empty());
    CHECK(!a.pop(v));
    a.push("7");
    CHECK(a.pop(v));
    CHECK(v == "7");
}
static void treeScenario() {
    Tree a;
    CHECK(a.isComplete());
    CHECK(!a.search(1));
    for (int i = 0; i < 40; ++i) {
        a.insert(i);
        CHECK(a.isComplete());
    }
    for (int i = 0; i < 40; ++i)
        CHECK(a.search(i));
    CHECK(!a.search(400));
    a.insert(0);
    auto v = a.values();
    CHECK(v.size() == 41);
    CHECK(v[0] == 0);
    CHECK(v[40] == 0);
}
template <class H> static void hashScenario() {
    H a(3);
    CHECK(!a.has(1));
    CHECK(!a.remove(1));
    set<int> ref;
    for (int v : {0, 1, -1, INT_MIN, INT_MAX, 123456, 456123, 999, 1000}) {
        a.add(v);
        ref.insert(v);
    }
    for (int v : ref) {
        CHECK(a.has(v));
        a.add(v);
    }
    CHECK(a.values() == vector<int>(ref.begin(), ref.end()));
    for (int v : ref)
        CHECK(a.remove(v));
    CHECK(a.values().empty());
    CHECK(!a.remove(0));
    ref.clear();
    mt19937 rng(42);
    for (int k = 0; k < 700; ++k) {
        int v = static_cast<int>(rng() % 600) - 300;
        if (rng() % 3) {
            a.add(v);
            ref.insert(v);
        } else {
            CHECK(a.remove(v) == (ref.erase(v) != 0));
        }
        CHECK(a.values() == vector<int>(ref.begin(), ref.end()));
        CHECK(a.has(v) == (ref.count(v) != 0));
    }
}
static void foldingScenario() {
    CHECK(fold(123456) == 579);
    CHECK(fold(-123456) == 579);
    CHECK(fold(0) == 0);
    CHECK(magnitude(INT64_MIN) == 9223372036854775808ULL);
    CHECK(fold(INT64_MIN) == 3077);
    THROWS(ChainTable(0));
    THROWS(ChainTable(-1));
}
template <class T> static void serializationScenario() {
    T a;
    // Empty and nonempty files, both formats, replacement and rollback.
    for (bool binary : {false, true}) {
        a.save("roundtrip.tmp", binary);
        T b;
        b.load("roundtrip.tmp", binary);
        CHECK(a.values() == b.values());
        a.save("roundtrip.tmp", binary);
        ifstream in("roundtrip.tmp", ios::binary);
        string bytes((istreambuf_iterator<char>(in)), {});
        for (size_t n = 0; n < bytes.size(); ++n) {
            ofstream out("bad.tmp", ios::binary);
            out.write(bytes.data(), static_cast<streamsize>(n));
            out.close();
            // Text files need not have a terminal newline.
            if (!binary && n + 1 == bytes.size())
                continue;
            auto before = b.values();
            THROWS(b.load("bad.tmp", binary));
            CHECK(b.values() == before);
        }
        ofstream out("bad.tmp", ios::binary);
        out << bytes << 'X';
        out.close();
        THROWS(b.load("bad.tmp", binary));
        CHECK(b.values() == a.values());
    }
    THROWS(a.load("missing_dir/file"));
    THROWS(a.save("missing_dir/file"));
}
template <class T, class Add> static void populatedSerialization(Add add) {
    T a;
    add(a, INT_MIN);
    add(a, 0);
    add(a, INT_MAX);
    add(a, -8);
    for (bool binary : {false, true}) {
        a.save("roundtrip.tmp", binary);
        T b;
        add(b, 999);
        b.load("roundtrip.tmp", binary);
        CHECK(a.values() == b.values());
        b.load("roundtrip.tmp", binary);
        CHECK(a.values() == b.values());
        if (binary) {
            ifstream in("roundtrip.tmp", ios::binary);
            string bytes((istreambuf_iterator<char>(in)), {});
            for (size_t cut = 0; cut < bytes.size(); ++cut) {
                ofstream out("bad.tmp", ios::binary);
                out.write(bytes.data(), static_cast<streamsize>(cut));
                out.close();
                auto before = b.values();
                THROWS(b.load("bad.tmp", true));
                CHECK(b.values() == before);
            }
        }
    }
}
static void invalidSerialization() {
    for (const string bytes :
         {"WRONG\n", "LR3/1 Tree\n-1\n", "LR3/1 Tree\n1000001\n", "LR3/1 Tree\nx\n",
          "LR3/1 Tree\n1\nx\n", "LR3/1 Tree\n1\n2147483648\n", "LR3/1 Tree\n1\n-2147483649\n"}) {
        ofstream out("bad.tmp");
        out << bytes;
        out.close();
        Tree a;
        a.insert(42);
        THROWS(a.load("bad.tmp"));
        CHECK(a.values() == vector<int>{42});
    }
    ofstream out("bad.tmp", ios::binary);
    out << "LR3/1 Tree\n";
    out.write("\xff\xff\xff\xff", 4);
    out.close();
    Tree a;
    THROWS(a.load("bad.tmp", true));
    THROWS(ser::write("bad.tmp", "Tree", vector<int>(1000001), false));
    a.insert(1);
    a.save("roundtrip.tmp", true);
    ifstream in("roundtrip.tmp", ios::binary);
    string bytes((istreambuf_iterator<char>(in)), {});
    bytes.pop_back();
    ofstream broken("bad.tmp", ios::binary);
    broken << bytes;
    broken.close();
    THROWS(a.load("bad.tmp", true));
    CHECK(a.values() == vector<int>{1});
}

template <class T, class Add> static void stringRoundtrip(Add add) {
    T a;
    for (const string &v : vector<string>{"", "два слова", "quote\"slash\\", "line\nnext",
                                          string("nul\0byte", 8), "123"})
        add(a, v);
    for (bool binary : {false, true}) {
        a.save("strings.tmp", binary);
        T b;
        add(b, "old");
        b.load("strings.tmp", binary);
        CHECK(a.values() == b.values());
        ifstream in("strings.tmp", ios::binary);
        string raw((istreambuf_iterator<char>(in)), {});
        for (size_t cut = 0; cut < raw.size(); ++cut) {
            ofstream out("bad.tmp", ios::binary);
            out.write(raw.data(), static_cast<streamsize>(cut));
            out.close();
            THROWS(b.load("bad.tmp", binary));
            CHECK(b.values() == a.values());
        }
    }
}
static void stringScenario() {
    stringRoundtrip<StringArray>([](auto &a, const string &s) { a.pushBack(s); });
    stringRoundtrip<SinglyList>([](auto &a, const string &s) { a.pushBack(s); });
    stringRoundtrip<DoublyList>([](auto &a, const string &s) { a.pushBack(s); });
    stringRoundtrip<StackDS>([](auto &a, const string &s) { a.push(s); });
    stringRoundtrip<QueueDS>([](auto &a, const string &s) { a.push(s); });
    for (const string payload :
         {"-1\n", "1000001\n", "x\n", "1\n16777217\n", "1\n-1\n", "1\n1\nx!", "1\nx\n"}) {
        ofstream out("bad.tmp", ios::binary);
        out << "LR3S/1 StringArray\n" << payload;
        out.close();
        StringArray a;
        a.pushBack("keep");
        THROWS(a.load("bad.tmp", false));
        CHECK(a.values() == vector<string>{"keep"});
    }
    THROWS(ser::writeStrings("bad.tmp", "StringArray", vector<string>(1000001), false));
    THROWS(
        ser::writeStrings("bad.tmp", "StringArray", vector<string>{string(16777217, 'x')}, true));
}
