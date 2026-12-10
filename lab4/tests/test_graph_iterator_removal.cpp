#include "catch.hpp"

#include "DirectedGraph.hpp"
#include "Lab4Exceptions.hpp"

#include <iterator>

namespace {

using IntGraph = DirectedGraph<int>;
using Edge = IntGraph::edge_type;

IntGraph make_cycle() {
    IntGraph graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);
    graph.add_vertex(4);
    graph.add_edge(1, 2);
    graph.add_edge(2, 3);
    graph.add_edge(3, 4);
    graph.add_edge(4, 1);
    return graph;
}

}

TEST_CASE("Directed graph removes a vertex by iterator", "[graph][iterator][remove]") {
    IntGraph graph = make_cycle();

    auto position = graph.begin();
    REQUIRE(*position == 1);

    auto next = graph.remove_vertex(position);

    REQUIRE(*next == 2);
    REQUIRE(graph.vertex_count() == 3);
    REQUIRE_FALSE(graph.contains_vertex(1));
    REQUIRE(graph.edge_count() == 2);
    REQUIRE(graph.contains_edge(2, 3));
    REQUIRE(graph.contains_edge(3, 4));
    REQUIRE_FALSE(graph.contains_edge(1, 2));
    REQUIRE_FALSE(graph.contains_edge(4, 1));
}

TEST_CASE("Directed graph removes a middle and a last vertex by iterator",
          "[graph][iterator][remove]") {
    IntGraph graph = make_cycle();

    auto middle = graph.begin();
    ++middle;
    auto after_middle = graph.remove_vertex(middle);

    REQUIRE(*after_middle == 3);
    REQUIRE(graph.vertex_count() == 3);
    REQUIRE_FALSE(graph.contains_vertex(2));

    auto last = std::prev(graph.end());
    REQUIRE(*last == 4);
    auto after_last = graph.remove_vertex(last);

    REQUIRE(after_last == graph.end());
    REQUIRE(graph.vertex_count() == 2);
}

TEST_CASE("Directed graph removes an edge by iterator", "[graph][iterator][remove]") {
    IntGraph graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);
    graph.add_edge(1, 2);
    graph.add_edge(2, 3);

    auto position = graph.edges_begin();
    const Edge first = *position;

    auto next = graph.remove_edge(position);

    REQUIRE(first == Edge{1, 2});
    REQUIRE_FALSE(graph.contains_edge(1, 2));
    REQUIRE(graph.contains_edge(2, 3));
    REQUIRE(graph.edge_count() == 1);
    REQUIRE(*next == Edge{2, 3});

    auto after_last = graph.remove_edge(next);

    REQUIRE(after_last == graph.edges_end());
    REQUIRE(graph.edge_count() == 0);
}

TEST_CASE("Directed graph rejects vertex iterators that do not belong to it",
          "[graph][iterator][exceptions]") {
    IntGraph graph = make_cycle();
    IntGraph other;
    other.add_vertex(10);

    REQUIRE_THROWS_AS(graph.remove_vertex(other.begin()), InvalidIteratorException);
    REQUIRE_THROWS_AS(graph.remove_vertex(graph.end()), InvalidIteratorException);

    IntGraph::vertex_iterator empty;
    REQUIRE_THROWS_AS(graph.remove_vertex(empty), InvalidIteratorException);
}

TEST_CASE("Directed graph rejects edge iterators that do not belong to it",
          "[graph][iterator][exceptions]") {
    IntGraph graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    IntGraph other;
    other.add_vertex(5);
    other.add_vertex(6);
    other.add_edge(5, 6);

    REQUIRE_THROWS_AS(graph.remove_edge(other.edges_begin()), InvalidIteratorException);
    REQUIRE_THROWS_AS(graph.remove_edge(graph.edges_end()), InvalidIteratorException);

    IntGraph::edge_iterator empty;
    REQUIRE_THROWS_AS(graph.remove_edge(empty), InvalidIteratorException);

    auto stale = graph.edges_begin();
    graph.remove_edge(1, 2);
    REQUIRE_THROWS_AS(graph.remove_edge(stale), InvalidIteratorException);
}
