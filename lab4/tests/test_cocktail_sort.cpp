#include "catch.hpp"

#include "CocktailSort.hpp"

#include <array>
#include <functional>
#include <list>
#include <string>
#include <vector>

namespace {

struct Record {
    int key;
    int order;
};

}

TEST_CASE("Cocktail sort handles empty and single-element ranges", "[sorting][cocktail]") {
    std::vector<int> empty;
    cocktail_sort(empty);
    REQUIRE(empty.empty());

    std::vector<int> single{42};
    cocktail_sort(single);
    REQUIRE(single == std::vector<int>{42});
}

TEST_CASE("Cocktail sort orders a pair of elements", "[sorting][cocktail]") {
    std::vector<int> values{2, 1};

    cocktail_sort(values);

    REQUIRE(values == std::vector<int>{1, 2});
}

TEST_CASE("Cocktail sort keeps an ordered collection unchanged", "[sorting][cocktail]") {
    std::vector<int> values{1, 2, 3, 4, 5};

    cocktail_sort(values);

    REQUIRE(values == std::vector<int>{1, 2, 3, 4, 5});
}

TEST_CASE("Cocktail sort orders a reversed collection", "[sorting][cocktail]") {
    std::vector<int> values{9, 7, 5, 3, 1};

    cocktail_sort(values.begin(), values.end());

    REQUIRE(values == std::vector<int>{1, 3, 5, 7, 9});
}

TEST_CASE("Cocktail sort handles duplicates and negative values", "[sorting][cocktail]") {
    std::vector<int> values{3, -1, 2, -1, 3, 0, 2};

    cocktail_sort(values);

    REQUIRE(values == std::vector<int>{-1, -1, 0, 2, 2, 3, 3});
}

TEST_CASE("Cocktail sort orders strings", "[sorting][cocktail]") {
    std::vector<std::string> values{"pear", "apple", "orange", "banana"};

    cocktail_sort(values);

    REQUIRE(values == std::vector<std::string>{"apple", "banana", "orange", "pear"});
}

TEST_CASE("Cocktail sort supports plain arrays", "[sorting][cocktail]") {
    std::array<int, 6> values{6, 4, 2, 5, 3, 1};

    cocktail_sort(values);

    REQUIRE(values == std::array<int, 6>{1, 2, 3, 4, 5, 6});
}

TEST_CASE("Cocktail sort accepts a custom comparator", "[sorting][cocktail]") {
    std::vector<int> values{4, 1, 3, 2};

    cocktail_sort(values, std::greater<>{});

    REQUIRE(values == std::vector<int>{4, 3, 2, 1});
}

TEST_CASE("Cocktail sort works with a subrange", "[sorting][cocktail]") {
    std::vector<int> values{100, 4, 1, 3, 2, 200};

    cocktail_sort(std::next(values.begin()), std::prev(values.end()));

    REQUIRE(values == std::vector<int>{100, 1, 2, 3, 4, 200});
}

TEST_CASE("Cocktail sort works with a linked list", "[sorting][cocktail]") {
    std::list<int> values{5, 1, 4, 2, 3};

    cocktail_sort(values);

    REQUIRE(values == std::list<int>{1, 2, 3, 4, 5});
}

TEST_CASE("Cocktail sort preserves the order of equal elements", "[sorting][cocktail]") {
    std::vector<Record> values{{2, 0}, {1, 1}, {2, 2}, {1, 3}};

    cocktail_sort(values, [](const Record& left, const Record& right) {
        return left.key < right.key;
    });

    REQUIRE(values.size() == 4);
    REQUIRE(values[0].order == 1);
    REQUIRE(values[1].order == 3);
    REQUIRE(values[2].order == 0);
    REQUIRE(values[3].order == 2);
}
