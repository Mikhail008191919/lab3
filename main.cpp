#include "array.h"
#include "doubly_list.h"
#include "hash.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"
#include "tree.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>
using namespace std;

template <class V> static void show(const vector<V> &data) {
    for (const auto &v : data) {
        if constexpr (is_same_v<V, string>)
            cout << quoted(v) << ' ';
        else
            cout << v << ' ';
    }
    cout << '\n';
}
template <class T> static bool fileCommand(T &obj, const string &op, istringstream &in) {
    if (op != "save" && op != "load")
        return false;
    string path, format;
    if (!(in >> path >> format) || (format != "text" && format != "bin"))
        throw runtime_error("Use: save/load filename text/bin");
    if (op == "save")
        obj.save(path, format == "bin");
    else
        obj.load(path, format == "bin");
    cout << "OK\n";
    return true;
}
static int number(istringstream &in) {
    int value;
    if (!(in >> value))
        throw runtime_error("Expected int32");
    return value;
}
static string textValue(istringstream &in) {
    string value;
    if (!(in >> quoted(value)))
        throw runtime_error("Expected string (use quotes for spaces)");
    return value;
}
template <class L> static void listCommand(L &a, const string &op, istringstream &in) {
    if (op == "print")
        show(a.values());
    else if (op == "pushFront")
        a.pushFront(textValue(in));
    else if (op == "pushBack")
        a.pushBack(textValue(in));
    else if (op == "popFront")
        cout << a.popFront() << '\n';
    else if (op == "popBack")
        cout << a.popBack() << '\n';
    else if (op == "remove")
        cout << a.removeValue(textValue(in)) << '\n';
    else if (op == "has")
        cout << a.contains(textValue(in)) << '\n';
    else if (op == "eraseBefore")
        cout << a.eraseBefore(textValue(in)) << '\n';
    else if (op == "eraseAfter")
        cout << a.eraseAfter(textValue(in)) << '\n';
    else if (op == "insertBefore" || op == "insertAfter") {
        string target = textValue(in), v = textValue(in);
        cout << (op == "insertBefore" ? a.insertBefore(target, v) : a.insertAfter(target, v))
             << '\n';
    } else if (!fileCommand(a, op, in))
        throw runtime_error("Unknown list operation");
}
template <class T> static void sequenceCommand(T &a, const string &op, istringstream &in) {
    if (op == "push")
        a.push(textValue(in));
    else if (op == "pop") {
        string v;
        if (a.pop(v))
            cout << v << '\n';
        else
            cout << "EMPTY\n";
    } else if (op == "print")
        show(a.values());
    else if (!fileCommand(a, op, in))
        throw runtime_error("Unknown operation");
}
template <class H> static void hashCommand(H &a, const string &op, istringstream &in) {
    if (op == "add")
        a.add(number(in));
    else if (op == "has")
        cout << a.has(number(in)) << '\n';
    else if (op == "remove")
        cout << a.remove(number(in)) << '\n';
    else if (op == "print")
        show(a.values());
    else if (!fileCommand(a, op, in))
        throw runtime_error("Unknown hash operation");
}
int main() {
    StringArray array;
    SinglyList singly;
    DoublyList doubly;
    StackDS stack;
    QueueDS queue;
    Tree tree;
    ChainTable chain;
    Cuckoo cuckoo;
    string line;
    while (cout << "LR3> " && getline(cin, line)) {
        istringstream in(line);
        string type, op;
        in >> type >> op;
        if (type.empty())
            continue;
        if (type == "exit")
            break;
        if (type == "help") {
            cout << "array: push, insert index value, get index, set index value, remove index, "
                    "print\n"
                 << "singly/doubly: pushFront, pushBack, popFront, popBack, insertBefore, "
                    "insertAfter, eraseBefore, eraseAfter, remove, has, print\n"
                 << "stack/queue: push value, pop, print\n"
                 << "tree: insert value, has value, check, print\n"
                 << "chain/cuckoo: add value, has value, remove value, print\n"
                 << "All: <type> save/load filename text/bin; exit\n";
            continue;
        }
        try {
            if (type == "singly")
                listCommand(singly, op, in);
            else if (type == "doubly")
                listCommand(doubly, op, in);
            else if (type == "stack")
                sequenceCommand(stack, op, in);
            else if (type == "queue")
                sequenceCommand(queue, op, in);
            else if (type == "chain")
                hashCommand(chain, op, in);
            else if (type == "cuckoo")
                hashCommand(cuckoo, op, in);
            else if (type == "tree") {
                if (op == "insert")
                    tree.insert(number(in));
                else if (op == "has")
                    cout << tree.search(number(in)) << '\n';
                else if (op == "check")
                    cout << tree.isComplete() << '\n';
                else if (op == "print")
                    show(tree.values());
                else if (!fileCommand(tree, op, in))
                    throw runtime_error("Unknown tree operation");
            } else if (type == "array") {
                if (op == "push")
                    array.pushBack(textValue(in));
                else if (op == "print")
                    show(array.values());
                else if (op == "remove")
                    cout << array.remove(number(in)) << '\n';
                else if (op == "get") {
                    string v;
                    if (array.get(number(in), v))
                        cout << v << '\n';
                    else
                        cout << "BAD INDEX\n";
                } else if (op == "insert" || op == "set") {
                    int i = number(in);
                    string v = textValue(in);
                    cout << (op == "insert" ? array.insert(i, v) : array.set(i, v)) << '\n';
                } else if (!fileCommand(array, op, in))
                    throw runtime_error("Unknown array operation");
            } else
                throw runtime_error("Unknown structure; enter help");
        } catch (const exception &e) {
            cout << "ERROR: " << e.what() << '\n';
        }
    }
}
