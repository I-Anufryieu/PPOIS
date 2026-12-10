#include "catch.hpp"

#include "DirectedGraph.hpp"

TEST_CASE("Empty directed graphs are equal", "[graph][compare]") {
    const DirectedGraph<int> first;
    const DirectedGraph<int> second;

    REQUIRE(first == second);
    REQUIRE_FALSE(first != second);
    REQUIRE_FALSE(first < second);
    REQUIRE_FALSE(first > second);
    REQUIRE(first <= second);
    REQUIRE(first >= second);
}

TEST_CASE("Directed graph comparison ignores insertion order", "[graph][compare]") {
    DirectedGraph<int> first;
    first.add_vertex(1);
    first.add_vertex(2);
    first.add_vertex(3);
    first.add_edge(1, 2);
    first.add_edge(2, 3);

    DirectedGraph<int> second;
    second.add_vertex(3);
    second.add_vertex(1);
    second.add_vertex(2);
    second.add_edge(2, 3);
    second.add_edge(1, 2);

    REQUIRE(first == second);
    REQUIRE_FALSE(first != second);
    REQUIRE_FALSE(first < second);
    REQUIRE_FALSE(first > second);
    REQUIRE(first <= second);
    REQUIRE(first >= second);
}

TEST_CASE("Directed graph compares vertex sets lexicographically", "[graph][compare]") {
    DirectedGraph<int> smaller;
    smaller.add_vertex(1);
    smaller.add_vertex(2);

    DirectedGraph<int> larger;
    larger.add_vertex(1);
    larger.add_vertex(2);
    larger.add_vertex(3);

    REQUIRE(smaller < larger);
    REQUIRE(larger > smaller);
    REQUIRE(smaller <= larger);
    REQUIRE(larger >= smaller);
    REQUIRE(smaller != larger);
    REQUIRE_FALSE(smaller == larger);
}

TEST_CASE("Directed graph compares vertex values after a common prefix", "[graph][compare]") {
    DirectedGraph<int> first;
    first.add_vertex(1);
    first.add_vertex(2);

    DirectedGraph<int> second;
    second.add_vertex(1);
    second.add_vertex(3);

    REQUIRE(first < second);
    REQUIRE(second > first);
}

TEST_CASE("Directed graph compares edge sets lexicographically", "[graph][compare]") {
    DirectedGraph<int> empty;
    empty.add_vertex(1);
    empty.add_vertex(2);

    DirectedGraph<int> linked;
    linked.add_vertex(2);
    linked.add_vertex(1);
    linked.add_edge(1, 2);

    REQUIRE(empty < linked);
    REQUIRE(linked > empty);
    REQUIRE(empty != linked);
}

TEST_CASE("Directed graph compares edge orientation lexicographically", "[graph][compare]") {
    DirectedGraph<int> forward;
    forward.add_vertex(1);
    forward.add_vertex(2);
    forward.add_edge(1, 2);

    DirectedGraph<int> backward;
    backward.add_vertex(2);
    backward.add_vertex(1);
    backward.add_edge(2, 1);

    REQUIRE(forward < backward);
    REQUIRE(backward > forward);
    REQUIRE(forward <= backward);
    REQUIRE(backward >= forward);
}

TEST_CASE("Directed graph compares edges after a common prefix", "[graph][compare]") {
    DirectedGraph<int> one_edge;
    one_edge.add_vertex(1);
    one_edge.add_vertex(2);
    one_edge.add_edge(1, 2);

    DirectedGraph<int> two_edges;
    two_edges.add_vertex(1);
    two_edges.add_vertex(2);
    two_edges.add_edge(1, 2);
    two_edges.add_edge(2, 1);

    REQUIRE(one_edge < two_edges);
    REQUIRE(two_edges > one_edge);
    REQUIRE(one_edge != two_edges);
}

TEST_CASE("Directed graph comparison operators are consistent", "[graph][compare]") {
    DirectedGraph<int> first;
    first.add_vertex(1);
    first.add_vertex(2);
    first.add_edge(1, 2);

    DirectedGraph<int> second;
    second.add_vertex(1);
    second.add_vertex(2);
    second.add_edge(2, 1);

    REQUIRE((first == second) == !(first != second));
    REQUIRE((first < second) == (second > first));
    REQUIRE((first <= second) == !(second < first));
    REQUIRE((first >= second) == !(first < second));
}
