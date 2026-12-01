#include <gtest/gtest.h>
#define CHECK(...) EXPECT_TRUE((__VA_ARGS__))
#define THROWS(...) EXPECT_THROW((__VA_ARGS__), std::exception)
#include "scenarios.h"
TEST(LR3, Array) {
    arrayScenario();
}
TEST(LR3, ArrayRandom) {
    arrayRandom();
}
TEST(LR3, Singly) {
    listScenario<SinglyList>();
}
TEST(LR3, Doubly) {
    listScenario<DoublyList>();
}
TEST(LR3, SinglyRandom) {
    listRandom<SinglyList>();
}
TEST(LR3, DoublyRandom) {
    listRandom<DoublyList>();
}
TEST(LR3, Stack) {
    stackScenario();
}
TEST(LR3, Queue) {
    queueScenario();
}
TEST(LR3, Tree) {
    treeScenario();
}
TEST(LR3, Chains) {
    hashScenario<ChainTable>();
}
TEST(LR3, CuckooHash) {
    hashScenario<Cuckoo>();
}
TEST(LR3, Folding) {
    foldingScenario();
}
TEST(LR3, InvalidFiles) {
    invalidSerialization();
}
TEST(LR3, Reverse) {
    reverseScenario();
    outputScenario();
}
TEST(LR3, StringArrayFiles) {
    serializationScenario<StringArray>();
    populatedSerialization<StringArray>([](StringArray &a, int v) { a.pushBack(to_string(v)); });
}
TEST(LR3, SinglyListFiles) {
    serializationScenario<SinglyList>();
    populatedSerialization<SinglyList>([](SinglyList &a, int v) { a.pushBack(to_string(v)); });
}
TEST(LR3, DoublyListFiles) {
    serializationScenario<DoublyList>();
    populatedSerialization<DoublyList>([](DoublyList &a, int v) { a.pushBack(to_string(v)); });
}
TEST(LR3, StackDSFiles) {
    serializationScenario<StackDS>();
    populatedSerialization<StackDS>([](StackDS &a, int v) { a.push(to_string(v)); });
}
TEST(LR3, QueueDSFiles) {
    serializationScenario<QueueDS>();
    populatedSerialization<QueueDS>([](QueueDS &a, int v) { a.push(to_string(v)); });
}
TEST(LR3, TreeFiles) {
    serializationScenario<Tree>();
    populatedSerialization<Tree>([](Tree &a, int v) { a.insert(v); });
}
TEST(LR3, ChainTableFiles) {
    serializationScenario<ChainTable>();
    populatedSerialization<ChainTable>([](ChainTable &a, int v) { a.add(v); });
}
TEST(LR3, CuckooFiles) {
    serializationScenario<Cuckoo>();
    populatedSerialization<Cuckoo>([](Cuckoo &a, int v) { a.add(v); });
}

TEST(LR3, Strings) {
    stringScenario();
}
