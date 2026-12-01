#include <iostream>
#include <stdexcept>
#define CHECK(...)                                                                                 \
    do {                                                                                           \
        if (!(__VA_ARGS__))                                                                        \
            throw std::runtime_error("Check failed line " + std::to_string(__LINE__));             \
    } while (0)
#define THROWS(...)                                                                                \
    do {                                                                                           \
        bool caught = false;                                                                       \
        try {                                                                                      \
            __VA_ARGS__;                                                                           \
        } catch (const std::exception &) {                                                         \
            caught = true;                                                                         \
        }                                                                                          \
        CHECK(caught);                                                                             \
    } while (0)
#include "scenarios.h"
int main() {
    stringScenario();
    std::cerr << "Array\n";
    {
        arrayScenario();
    }
    std::cerr << "ArrayRandom\n";
    {
        arrayRandom();
    }
    std::cerr << "Singly\n";
    {
        listScenario<SinglyList>();
    }
    std::cerr << "Doubly\n";
    {
        listScenario<DoublyList>();
    }
    std::cerr << "SinglyRandom\n";
    {
        listRandom<SinglyList>();
    }
    std::cerr << "DoublyRandom\n";
    {
        listRandom<DoublyList>();
    }
    std::cerr << "Stack\n";
    {
        stackScenario();
    }
    std::cerr << "Queue\n";
    {
        queueScenario();
    }
    std::cerr << "Tree\n";
    {
        treeScenario();
    }
    std::cerr << "Chains\n";
    {
        hashScenario<ChainTable>();
    }
    std::cerr << "CuckooHash\n";
    {
        hashScenario<Cuckoo>();
    }
    std::cerr << "Folding\n";
    {
        foldingScenario();
    }
    std::cerr << "InvalidFiles\n";
    {
        invalidSerialization();
    }
    std::cerr << "Reverse\n";
    {
        reverseScenario();
        outputScenario();
    }
    std::cerr << "StringArrayFiles\n";
    {
        serializationScenario<StringArray>();
        populatedSerialization<StringArray>(
            [](StringArray &a, int v) { a.pushBack(to_string(v)); });
    }
    std::cerr << "SinglyListFiles\n";
    {
        serializationScenario<SinglyList>();
        populatedSerialization<SinglyList>([](SinglyList &a, int v) { a.pushBack(to_string(v)); });
    }
    std::cerr << "DoublyListFiles\n";
    {
        serializationScenario<DoublyList>();
        populatedSerialization<DoublyList>([](DoublyList &a, int v) { a.pushBack(to_string(v)); });
    }
    std::cerr << "StackDSFiles\n";
    {
        serializationScenario<StackDS>();
        populatedSerialization<StackDS>([](StackDS &a, int v) { a.push(to_string(v)); });
    }
    std::cerr << "QueueDSFiles\n";
    {
        serializationScenario<QueueDS>();
        populatedSerialization<QueueDS>([](QueueDS &a, int v) { a.push(to_string(v)); });
    }
    std::cerr << "TreeFiles\n";
    {
        serializationScenario<Tree>();
        populatedSerialization<Tree>([](Tree &a, int v) { a.insert(v); });
    }
    std::cerr << "ChainTableFiles\n";
    {
        serializationScenario<ChainTable>();
        populatedSerialization<ChainTable>([](ChainTable &a, int v) { a.add(v); });
    }
    std::cerr << "CuckooFiles\n";
    {
        serializationScenario<Cuckoo>();
        populatedSerialization<Cuckoo>([](Cuckoo &a, int v) { a.add(v); });
    }
}
