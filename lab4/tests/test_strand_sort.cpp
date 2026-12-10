#include "catch.hpp"

#include "StrandSort.hpp"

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

TEST_CASE("Strand sort handles empty and single-element ranges", "[sorting][strand]") {
    std::vector<int> empty;
    strand_sort(empty);
    REQUIRE(empty.empty());

    std::vector<int> single{42};
    strand_sort(single);
    REQUIRE(single == std::vector<int>{42});
}

TEST_CASE("Strand sort orders a pair of elements", "[sorting][strand]") {
    std::vector<int> values{2, 1};

    strand_sort(values);

    REQUIRE(values == std::vector<int>{1, 2});
}

TEST_CASE("Strand sort keeps an ordered collection unchanged", "[sorting][strand]") {
    std::vector<int> values{1, 2, 3, 4, 5};

    strand_sort(values);

    REQUIRE(values == std::vector<int>{1, 2, 3, 4, 5});
}

TEST_CASE("Strand sort orders a reversed collection", "[sorting][strand]") {
    std::vector<int> values{9, 7, 5, 3, 1};

    strand_sort(values.begin(), values.end());

    REQUIRE(values == std::vector<int>{1, 3, 5, 7, 9});
}

TEST_CASE("Strand sort handles duplicates and negative values", "[sorting][strand]") {
    std::vector<int> values{3, -1, 2, -1, 3, 0, 2};

    strand_sort(values);

    REQUIRE(values == std::vector<int>{-1, -1, 0, 2, 2, 3, 3});
}

TEST_CASE("Strand sort orders strings", "[sorting][strand]") {
    std::vector<std::string> values{"pear", "apple", "orange", "banana"};

    strand_sort(values);

    REQUIRE(values == std::vector<std::string>{"apple", "banana", "orange", "pear"});
}

TEST_CASE("Strand sort supports plain arrays", "[sorting][strand]") {
    std::array<int, 6> values{6, 4, 2, 5, 3, 1};

    strand_sort(values);

    REQUIRE(values == std::array<int, 6>{1, 2, 3, 4, 5, 6});
}

TEST_CASE("Strand sort accepts a custom comparator", "[sorting][strand]") {
    std::vector<int> values{4, 1, 3, 2};

    strand_sort(values, std::greater<>{});

    REQUIRE(values == std::vector<int>{4, 3, 2, 1});
}

TEST_CASE("Strand sort works with a subrange", "[sorting][strand]") {
    std::vector<int> values{100, 4, 1, 3, 2, 200};

    strand_sort(std::next(values.begin()), std::prev(values.end()));

    REQUIRE(values == std::vector<int>{100, 1, 2, 3, 4, 200});
}

TEST_CASE("Strand sort works with a linked list", "[sorting][strand]") {
    std::list<int> values{5, 1, 4, 2, 3};

    strand_sort(values);

    REQUIRE(values == std::list<int>{1, 2, 3, 4, 5});
}

TEST_CASE("Strand sort uses a comparator for custom objects", "[sorting][strand]") {
    std::vector<Record> values{{2, 0}, {1, 1}, {2, 2}, {1, 3}};

    strand_sort(values, [](const Record& left, const Record& right) {
        return left.key < right.key;
    });

    REQUIRE(values.size() == 4);
    REQUIRE(values[0].key == 1);
    REQUIRE(values[1].key == 1);
    REQUIRE(values[2].key == 2);
    REQUIRE(values[3].key == 2);
}
