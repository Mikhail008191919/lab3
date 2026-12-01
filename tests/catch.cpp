#if __has_include(<catch2/catch_all.hpp>)
#include <catch2/catch_all.hpp>
#else
#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#endif
#define THROWS(...) REQUIRE_THROWS((__VA_ARGS__))
#include "scenarios.h"
TEST_CASE("Array") {
    arrayScenario();
}
TEST_CASE("ArrayRandom") {
    arrayRandom();
}
TEST_CASE("Singly") {
    listScenario<SinglyList>();
}
TEST_CASE("Doubly") {
    listScenario<DoublyList>();
}
TEST_CASE("SinglyRandom") {
    listRandom<SinglyList>();
}
TEST_CASE("DoublyRandom") {
    listRandom<DoublyList>();
}
TEST_CASE("Stack") {
    stackScenario();
}
TEST_CASE("Queue") {
    queueScenario();
}
TEST_CASE("Tree") {
    treeScenario();
}
TEST_CASE("Chains") {
    hashScenario<ChainTable>();
}
TEST_CASE("CuckooHash") {
    hashScenario<Cuckoo>();
}
TEST_CASE("Folding") {
    foldingScenario();
}
TEST_CASE("InvalidFiles") {
    invalidSerialization();
}
TEST_CASE("Reverse") {
    reverseScenario();
    outputScenario();
}
TEST_CASE("StringArrayFiles") {
    serializationScenario<StringArray>();
    populatedSerialization<StringArray>([](StringArray &a, int v) { a.pushBack(to_string(v)); });
}
TEST_CASE("SinglyListFiles") {
    serializationScenario<SinglyList>();
    populatedSerialization<SinglyList>([](SinglyList &a, int v) { a.pushBack(to_string(v)); });
}
TEST_CASE("DoublyListFiles") {
    serializationScenario<DoublyList>();
    populatedSerialization<DoublyList>([](DoublyList &a, int v) { a.pushBack(to_string(v)); });
}
TEST_CASE("StackDSFiles") {
    serializationScenario<StackDS>();
    populatedSerialization<StackDS>([](StackDS &a, int v) { a.push(to_string(v)); });
}
TEST_CASE("QueueDSFiles") {
    serializationScenario<QueueDS>();
    populatedSerialization<QueueDS>([](QueueDS &a, int v) { a.push(to_string(v)); });
}
TEST_CASE("TreeFiles") {
    serializationScenario<Tree>();
    populatedSerialization<Tree>([](Tree &a, int v) { a.insert(v); });
}
TEST_CASE("ChainTableFiles") {
    serializationScenario<ChainTable>();
    populatedSerialization<ChainTable>([](ChainTable &a, int v) { a.add(v); });
}
TEST_CASE("CuckooFiles") {
    serializationScenario<Cuckoo>();
    populatedSerialization<Cuckoo>([](Cuckoo &a, int v) { a.add(v); });
}

TEST_CASE("Strings") {
    stringScenario();
}
