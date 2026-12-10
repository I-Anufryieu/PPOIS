#include "catch.hpp"

#include "DirectedGraph.hpp"
#include "Lab4Exceptions.hpp"

#include <initializer_list>

TEST_CASE("Directed graph computes vertex degrees", "[graph][degree]") {
    DirectedGraph<int> graph;
    for (const int value : {1, 2, 3, 4}) {
        graph.add_vertex(value);
    }
    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 3);
    graph.add_edge(3, 1);
    graph.add_edge(3, 4);

    REQUIRE(graph.out_degree(1) == 2);
    REQUIRE(graph.out_degree(2) == 1);
    REQUIRE(graph.out_degree(3) == 2);
    REQUIRE(graph.out_degree(4) == 0);

    REQUIRE(graph.in_degree(1) == 1);
    REQUIRE(graph.in_degree(2) == 1);
    REQUIRE(graph.in_degree(3) == 2);
    REQUIRE(graph.in_degree(4) == 1);

    REQUIRE(graph.vertex_degree(1) == 3);
    REQUIRE(graph.vertex_degree(2) == 2);
    REQUIRE(graph.vertex_degree(3) == 4);
    REQUIRE(graph.vertex_degree(4) == 1);

    graph.add_vertex(5);
    REQUIRE(graph.vertex_degree(5) == 0);
    REQUIRE(graph.in_degree(5) == 0);
    REQUIRE(graph.out_degree(5) == 0);

    REQUIRE_THROWS_AS(graph.in_degree(99), VertexNotFoundException);
    REQUIRE_THROWS_AS(graph.out_degree(99), VertexNotFoundException);
    REQUIRE_THROWS_AS(graph.vertex_degree(99), VertexNotFoundException);
}

TEST_CASE("Directed graph counts opposite edges separately", "[graph][degree]") {
    DirectedGraph<int> graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);
    graph.add_edge(2, 1);

    REQUIRE(graph.out_degree(1) == 1);
    REQUIRE(graph.in_degree(1) == 1);
    REQUIRE(graph.vertex_degree(1) == 2);
    REQUIRE(graph.vertex_degree(2) == 2);
}

TEST_CASE("Directed graph computes edge degrees", "[graph][degree]") {
    DirectedGraph<int> graph;
    for (const int value : {1, 2, 3, 4}) {
        graph.add_vertex(value);
    }
    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 3);
    graph.add_edge(3, 1);
    graph.add_edge(3, 4);

    REQUIRE(graph.edge_degree(1, 2) == 3);
    REQUIRE(graph.edge_degree(1, 3) == 4);
    REQUIRE(graph.edge_degree(2, 3) == 4);
    REQUIRE(graph.edge_degree(3, 1) == 4);
    REQUIRE(graph.edge_degree(3, 4) == 3);

    REQUIRE_THROWS_AS(graph.edge_degree(2, 1), EdgeNotFoundException);
    REQUIRE_THROWS_AS(graph.edge_degree(1, 99), VertexNotFoundException);
    REQUIRE_THROWS_AS(graph.edge_degree(99, 1), VertexNotFoundException);
}

TEST_CASE("Directed graph reports zero for an isolated edge", "[graph][degree]") {
    DirectedGraph<int> graph;
    graph.add_vertex(10);
    graph.add_vertex(20);
    graph.add_edge(10, 20);

    REQUIRE(graph.edge_degree(10, 20) == 0);
}

TEST_CASE("Directed graph counts a reverse edge once as adjacent", "[graph][degree]") {
    DirectedGraph<int> graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);
    graph.add_edge(2, 1);

    REQUIRE(graph.edge_degree(1, 2) == 1);
    REQUIRE(graph.edge_degree(2, 1) == 1);
}
