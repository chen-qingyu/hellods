#include "tool.hpp"

#include "../sources/Map/HashMap.hpp"
#include "../sources/Map/TreeMap.hpp"

TEMPLATE_TEST_CASE("Map", "[map]", (HashMap<int, std::string>), (TreeMap<int, std::string>))
{
    using Map = TestType;

    // Lifecycle
    Map empty;
    Map some = {{1, "one"}, {2, "two"}, {3, "three"}};

    Map copy = some; // Copy constructor
    REQUIRE(copy == Map({{1, "one"}, {2, "two"}, {3, "three"}}));

    copy = empty; // Copy assignment
    REQUIRE(copy == Map());
    copy = some;
    REQUIRE(copy == Map({{1, "one"}, {2, "two"}, {3, "three"}}));
    copy = copy;
    REQUIRE(copy == Map({{1, "one"}, {2, "two"}, {3, "three"}}));

    Map mv = std::move(copy); // Move constructor
    REQUIRE(mv == Map({{1, "one"}, {2, "two"}, {3, "three"}}));

    copy = std::move(mv); // Move assignment
    REQUIRE(copy == Map({{1, "one"}, {2, "two"}, {3, "three"}}));
    copy = std::move(copy);
    REQUIRE(copy == Map({{1, "one"}, {2, "two"}, {3, "three"}}));

    // Comparison
    REQUIRE(empty == Map());
    REQUIRE(some == Map({{1, "one"}, {2, "two"}, {3, "three"}}));
    REQUIRE(empty != some);
    REQUIRE(some != Map({{1, "one"}, {2, "two"}, {4, "four"}}));

    REQUIRE(Map({{1, "one"}, {2, "two"}, {3, "three"}}) != Map({{1, "one"}, {2, "two"}, {3, "333"}}));
    REQUIRE(Map({{1, "one"}, {2, "two"}, {3, "three"}}) != Map({{1, "one"}, {2, "two"}, {4, "three"}}));

    // Access
    REQUIRE(some[1] == "one");
    some[1] = "+1";
    REQUIRE(some[1] == "+1");
    some[1] = "one";
    REQUIRE(some[1] == "one");

    const Map const_map = {{1, "one"}, {2, "two"}, {3, "three"}};
    REQUIRE(const_map[1] == "one");

    REQUIRE_THROWS_MATCHES(empty[1], std::runtime_error, Message("Error: The key-value pair does not exist."));
    REQUIRE_THROWS_MATCHES(some[4], std::runtime_error, Message("Error: The key-value pair does not exist."));

    // Iterator
    REQUIRE(empty.begin() == empty.end());

    // forward iteration (range-for uses ++it internally)
    std::set<int> keys;
    for (const auto& e : some)
    {
        keys.insert(e.key());
    }
    REQUIRE(keys == std::set<int>({1, 2, 3}));

    auto mutable_it = some.begin();
    mutable_it->value() = "ONE";
    REQUIRE(some[mutable_it->key()] == "ONE");
    mutable_it->value() = "one";

    // backward iteration via --it from end back to begin
    auto it = some.end();
    keys.clear();
    while (it != some.begin())
    {
        --it;
        keys.insert(it->key());
    }
    REQUIRE(keys == std::set<int>({1, 2, 3}));

    // Examination
    REQUIRE(empty.size() == 0);
    REQUIRE(some.size() == 3);

    REQUIRE(empty.is_empty() == true);
    REQUIRE(some.is_empty() == false);

    REQUIRE(empty.find(1) == empty.end());
    REQUIRE(some.find(2)->key() == 2);
    REQUIRE(some.find(2)->value() == "two");

    auto found = some.find(2);
    found->value() = "TWO";
    REQUIRE(some[2] == "TWO");
    found->value() = "two";

    REQUIRE(some.find(4) == some.end());

    REQUIRE(empty.contains(1) == false);
    REQUIRE(empty.contains(0) == false);
    REQUIRE(some.contains(1) == true);
    REQUIRE(some.contains(0) == false);

    // Manipulation
    REQUIRE(empty.insert(1, "one") == true);
    REQUIRE(empty == Map({{1, "one"}}));
    REQUIRE(empty.insert(1, "one!") == false);
    REQUIRE(empty == Map({{1, "one"}}));

    REQUIRE(empty.remove(1) == true);
    REQUIRE(empty == Map({}));
    REQUIRE(empty.remove(1) == false);
    REQUIRE(empty == Map({}));

    some.clear();
    REQUIRE(some == empty);
    some.clear(); // double clear
    REQUIRE(some == empty);

    for (int i = 0; i < 100; i++)
    {
        REQUIRE(empty.insert(i, std::to_string(i)) == true);
    }
    REQUIRE(empty.size() == 100);
    for (int i = 0; i < 100; i++)
    {
        REQUIRE(empty.contains(i) == true);
        REQUIRE(empty[i] == std::to_string(i));
    }
    for (int i = 0; i < 100; i++)
    {
        REQUIRE(empty.remove(i) == true);
    }
    REQUIRE(empty.size() == 0);

    // Print
    std::ostringstream oss;

    oss << Map({});
    REQUIRE(oss.str() == "Map()");
    oss.str("");

    oss << Map({{1, "one"}});
    REQUIRE(oss.str() == "Map(1: one)");
    oss.str("");

    oss << Map({{1, "one"}, {2, "two"}, {3, "three"}});
    REQUIRE(oss.str() == "Map(1: one, 2: two, 3: three)");
    oss.str("");
}

TEST_CASE("Map equality across implementations", "[map]")
{
    HashMap<int, std::string> hash = {{9, "nine"}, {1, "one"}, {17, "seventeen"}, {25, "twenty-five"}, {33, "thirty-three"}};
    TreeMap<int, std::string> tree = {{1, "one"}, {9, "nine"}, {17, "seventeen"}, {25, "twenty-five"}, {33, "thirty-three"}};

    REQUIRE(hash == tree);
    REQUIRE(tree == hash);

    const Map<int, std::string>& hash_base = hash;
    const Map<int, std::string>& tree_base = tree;
    REQUIRE(hash_base == tree_base);

    const detail::ConstIterable<detail::MapEntry<int, std::string>>& hash_iterable = hash;
    const detail::ConstIterable<detail::MapEntry<int, std::string>>& tree_iterable = tree;
    REQUIRE(hash_iterable == tree_iterable);

    TreeMap<int, std::string> different_value = {{1, "one"}, {9, "nine"}, {17, "seventeen"}, {25, "twenty-five"}, {33, "THIRTY-THREE"}};
    REQUIRE(hash != different_value);
    REQUIRE(tree != different_value);

    TreeMap<int, std::string> different_key = {{1, "one"}, {9, "nine"}, {17, "seventeen"}, {25, "twenty-five"}, {34, "thirty-four"}};
    REQUIRE(hash != different_key);
}
