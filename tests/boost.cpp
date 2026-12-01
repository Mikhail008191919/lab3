#define BOOST_TEST_MODULE LR3
#include <boost/test/included/unit_test.hpp>
#define CHECK(...) BOOST_CHECK((__VA_ARGS__))
#define THROWS(...) BOOST_CHECK_THROW((__VA_ARGS__), std::exception)
#include "scenarios.h"
BOOST_AUTO_TEST_SUITE(LR3Tests)
BOOST_AUTO_TEST_CASE(Array) {
    arrayScenario();
}
BOOST_AUTO_TEST_CASE(ArrayRandom) {
    arrayRandom();
}
BOOST_AUTO_TEST_CASE(Singly) {
    listScenario<SinglyList>();
}
BOOST_AUTO_TEST_CASE(Doubly) {
    listScenario<DoublyList>();
}
BOOST_AUTO_TEST_CASE(SinglyRandom) {
    listRandom<SinglyList>();
}
BOOST_AUTO_TEST_CASE(DoublyRandom) {
    listRandom<DoublyList>();
}
BOOST_AUTO_TEST_CASE(Stack) {
    stackScenario();
}
BOOST_AUTO_TEST_CASE(Queue) {
    queueScenario();
}
BOOST_AUTO_TEST_CASE(TreeOperations) {
    treeScenario();
}
BOOST_AUTO_TEST_CASE(Chains) {
    hashScenario<ChainTable>();
}
BOOST_AUTO_TEST_CASE(CuckooHash) {
    hashScenario<Cuckoo>();
}
BOOST_AUTO_TEST_CASE(Folding) {
    foldingScenario();
}
BOOST_AUTO_TEST_CASE(InvalidFiles) {
    invalidSerialization();
}
BOOST_AUTO_TEST_CASE(Reverse) {
    reverseScenario();
    outputScenario();
}
BOOST_AUTO_TEST_CASE(StringArrayFiles) {
    serializationScenario<StringArray>();
    populatedSerialization<StringArray>([](StringArray &a, int v) { a.pushBack(to_string(v)); });
}
BOOST_AUTO_TEST_CASE(SinglyListFiles) {
    serializationScenario<SinglyList>();
    populatedSerialization<SinglyList>([](SinglyList &a, int v) { a.pushBack(to_string(v)); });
}
BOOST_AUTO_TEST_CASE(DoublyListFiles) {
    serializationScenario<DoublyList>();
    populatedSerialization<DoublyList>([](DoublyList &a, int v) { a.pushBack(to_string(v)); });
}
BOOST_AUTO_TEST_CASE(StackDSFiles) {
    serializationScenario<StackDS>();
    populatedSerialization<StackDS>([](StackDS &a, int v) { a.push(to_string(v)); });
}
BOOST_AUTO_TEST_CASE(QueueDSFiles) {
    serializationScenario<QueueDS>();
    populatedSerialization<QueueDS>([](QueueDS &a, int v) { a.push(to_string(v)); });
}
BOOST_AUTO_TEST_CASE(TreeFiles) {
    serializationScenario<Tree>();
    populatedSerialization<Tree>([](Tree &a, int v) { a.insert(v); });
}
BOOST_AUTO_TEST_CASE(ChainTableFiles) {
    serializationScenario<ChainTable>();
    populatedSerialization<ChainTable>([](ChainTable &a, int v) { a.add(v); });
}
BOOST_AUTO_TEST_CASE(CuckooFiles) {
    serializationScenario<Cuckoo>();
    populatedSerialization<Cuckoo>([](Cuckoo &a, int v) { a.add(v); });
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_CASE(Strings) {
    stringScenario();
}
