#include "tool.hpp"

#include <random>

#include "../sources/Set/HashSet.hpp"
#include "../sources/Set/SkipListSet.hpp"
#include "../sources/Set/TreeSet.hpp"

TEMPLATE_TEST_CASE("Set", "[set]", HashSet<int>, TreeSet<int>, SkipListSet<int>)
{
    using Set = TestType;

    // Lifecycle
    Set empty;
    Set some = {1, 2, 3};

    Set copy = some; // Copy constructor
    REQUIRE(copy == Set({1, 2, 3}));

    copy = empty; // Copy assignment
    REQUIRE(copy == Set());
    copy = some;
    REQUIRE(copy == Set({1, 2, 3}));
    copy = copy;
    REQUIRE(copy == Set({1, 2, 3}));

    Set mv = std::move(copy); // Move constructor
    REQUIRE(mv == Set({1, 2, 3}));

    copy = std::move(mv); // Move assignment
    REQUIRE(copy == Set({1, 2, 3}));
    copy = std::move(copy);
    REQUIRE(copy == Set({1, 2, 3}));

    // Comparison
    REQUIRE(empty == Set());
    REQUIRE(some == Set({1, 2, 3}));
    REQUIRE(empty != some);
    REQUIRE(some != Set({1, 2, 4}));
    REQUIRE(some != Set({1, 2}));

    // Iterator
    REQUIRE(empty.begin() == empty.end());

    // forward iteration (range-for uses ++it internally)
    std::set<int> elements;
    for (const auto& e : some)
    {
        elements.insert(e);
    }
    REQUIRE(elements == std::set<int>({1, 2, 3}));

    // backward iteration via --it from end back to begin
    auto it = some.end();
    elements.clear();
    while (it != some.begin())
    {
        --it;
        elements.insert(*it);
    }
    REQUIRE(elements == std::set<int>({1, 2, 3}));

    // Examination
    REQUIRE(empty.size() == 0);
    REQUIRE(some.size() == 3);

    REQUIRE(empty.is_empty() == true);
    REQUIRE(some.is_empty() == false);

    REQUIRE(empty.find(1) == empty.end());
    REQUIRE(*some.find(2) == 2);
    REQUIRE(some.find(4) == some.end());

    REQUIRE(empty.contains(1) == false);
    REQUIRE(empty.contains(0) == false);
    REQUIRE(some.contains(1) == true);
    REQUIRE(some.contains(0) == false);

    // Manipulation
    REQUIRE(empty.insert(1) == true);
    REQUIRE(empty == Set({1}));
    REQUIRE(empty.insert(1) == false);
    REQUIRE(empty == Set({1}));

    REQUIRE(empty.remove(1) == true);
    REQUIRE(empty == Set({}));
    REQUIRE(empty.remove(1) == false);
    REQUIRE(empty == Set({}));

    some.clear();
    REQUIRE(some == empty);
    some.clear(); // double clear
    REQUIRE(some == empty);

    for (int i = 0; i < 100; i++)
    {
        REQUIRE(empty.insert(i) == true);
    }
    REQUIRE(empty.size() == 100);
    for (int i = 0; i < 100; i++)
    {
        REQUIRE(empty.contains(i) == true);
    }
    for (int i = 0; i < 100; i++)
    {
        REQUIRE(empty.remove(i) == true);
    }
    REQUIRE(empty.size() == 0);

    // Print
    std::ostringstream oss;

    oss << Set({});
    REQUIRE(oss.str() == "Set()");
    oss.str("");

    oss << Set({1});
    REQUIRE(oss.str() == "Set(1)");
    oss.str("");

    oss << Set({1, 2, 3});
    REQUIRE(oss.str() == "Set(1, 2, 3)");
    oss.str("");
}

TEST_CASE("Set equality across implementations", "[set]")
{
    HashSet<int> hash = {9, 1, 17, 25, 33};
    TreeSet<int> tree = {1, 9, 17, 25, 33};
    SkipListSet<int> skip = {33, 17, 9, 25, 1};

    REQUIRE(hash == tree);
    REQUIRE(tree == hash);
    REQUIRE(hash == skip);
    REQUIRE(skip == hash);
    REQUIRE(tree == skip);
    REQUIRE(skip == tree);

    const Set<int>& hash_base = hash;
    const Set<int>& tree_base = tree;
    REQUIRE(hash_base == tree_base);

    const detail::ConstIterable<int>& hash_iterable = hash;
    const detail::ConstIterable<int>& tree_iterable = tree;
    REQUIRE(hash_iterable == tree_iterable);

    TreeSet<int> different = {1, 9, 17, 25, 34};
    REQUIRE(hash != different);
    REQUIRE(tree != different);
    REQUIRE(skip != different);
}

TEST_CASE("SkipListSet ordering", "[set]")
{
    SkipListSet<int> set = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    REQUIRE(set.size() == 7);

    // The bottom level must be traversed in ascending order.
    const int expected[] = {1, 2, 3, 4, 5, 6, 9};
    int index = 0;
    for (int element : set)
    {
        REQUIRE(element == expected[index]);
        ++index;
    }
    REQUIRE(index == 7);

    // Compare with std::set under a deterministic mix of inserts and removals.
    std::mt19937 generator(20261215);
    std::set<int> reference;
    SkipListSet<int> random_set;
    for (int round = 0; round < 2000; ++round)
    {
        int value = static_cast<int>(generator() % 500);
        bool inserted = random_set.insert(value);
        bool reference_inserted = reference.insert(value).second;
        REQUIRE(inserted == reference_inserted);

        if (round % 3 == 0)
        {
            int victim = static_cast<int>(generator() % 500);
            bool removed = random_set.remove(victim);
            bool reference_removed = reference.erase(victim) != 0;
            REQUIRE(removed == reference_removed);
        }
    }

    REQUIRE(random_set.size() == static_cast<int>(reference.size()));

    auto reference_it = reference.begin();
    for (int element : random_set)
    {
        REQUIRE(reference_it != reference.end());
        REQUIRE(element == *reference_it);
        ++reference_it;
    }
    REQUIRE(reference_it == reference.end());

    auto it = random_set.end();
    auto reference_rit = reference.rbegin();
    while (it != random_set.begin())
    {
        --it;
        REQUIRE(reference_rit != reference.rend());
        REQUIRE(*it == *reference_rit);
        ++reference_rit;
    }
    REQUIRE(reference_rit == reference.rend());
}
