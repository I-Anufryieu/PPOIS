#include "catch.hpp"

#include "Book.hpp"
#include "DirectedGraph.hpp"
#include "Lab4Exceptions.hpp"

#include <string>
#include <type_traits>
#include <utility>
#include <vector>

static_assert(std::is_same<DirectedGraph<int>::value_type, int>::value,
              "value_type must describe the vertex value");
static_assert(std::is_same<DirectedGraph<int>::vertex_type, int>::value,
              "vertex_type must describe the vertex value");
static_assert(std::is_same<DirectedGraph<int>::edge_type, std::pair<int, int>>::value,
              "edge_type must be a pair of vertex values");
static_assert(std::is_same<DirectedGraph<int>::size_type, std::size_t>::value,
              "size_type must be std::size_t");

TEST_CASE("Directed graph starts empty", "[graph]") {
    DirectedGraph<int> graph;

    REQUIRE(graph.empty());
    REQUIRE(graph.vertex_count() == 0);
    REQUIRE(graph.edge_count() == 0);
    REQUIRE_FALSE(graph.contains_vertex(42));
    REQUIRE_FALSE(graph.contains_edge(1, 2));
}

TEST_CASE("Directed graph adds vertices", "[graph]") {
    DirectedGraph<int> graph;

    graph.add_vertex(10);
    graph.add_vertex(20);
    graph.add_vertex(30);

    REQUIRE_FALSE(graph.empty());
    REQUIRE(graph.vertex_count() == 3);
    REQUIRE(graph.contains_vertex(10));
    REQUIRE(graph.contains_vertex(20));
    REQUIRE(graph.contains_vertex(30));
    REQUIRE_FALSE(graph.contains_vertex(40));

    REQUIRE_THROWS_AS(graph.add_vertex(10), DuplicateVertexException);
    REQUIRE(graph.vertex_count() == 3);
}

TEST_CASE("Directed graph adds directed edges", "[graph]") {
    DirectedGraph<int> graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(2, 3);

    REQUIRE(graph.edge_count() == 2);
    REQUIRE(graph.contains_edge(1, 2));
    REQUIRE(graph.contains_edge(2, 3));
    REQUIRE_FALSE(graph.contains_edge(2, 1));
    REQUIRE_FALSE(graph.contains_edge(3, 2));

    const DirectedGraph<int>::edge_type edge{3, 1};
    graph.add_edge(edge.first, edge.second);
    REQUIRE(graph.contains_edge(edge.first, edge.second));
    REQUIRE(graph.edge_count() == 3);

    REQUIRE_THROWS_AS(graph.add_edge(1, 1), LoopEdgeException);
    REQUIRE_THROWS_AS(graph.add_edge(1, 2), DuplicateEdgeException);
    REQUIRE_THROWS_AS(graph.add_edge(1, 4), VertexNotFoundException);
    REQUIRE_THROWS_AS(graph.add_edge(4, 1), VertexNotFoundException);
    REQUIRE(graph.edge_count() == 3);
}

TEST_CASE("Directed graph removes edges", "[graph]") {
    DirectedGraph<int> graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);
    graph.add_edge(2, 1);

    graph.remove_edge(1, 2);

    REQUIRE_FALSE(graph.contains_edge(1, 2));
    REQUIRE(graph.contains_edge(2, 1));
    REQUIRE(graph.edge_count() == 1);

    REQUIRE_THROWS_AS(graph.remove_edge(1, 2), EdgeNotFoundException);
    REQUIRE_THROWS_AS(graph.remove_edge(1, 3), VertexNotFoundException);
}

TEST_CASE("Directed graph removes a vertex with its incident edges", "[graph]") {
    DirectedGraph<int> graph;
    for (const int value : std::vector<int>{1, 2, 3, 4}) {
        graph.add_vertex(value);
    }
    graph.add_edge(1, 2);
    graph.add_edge(2, 3);
    graph.add_edge(3, 1);
    graph.add_edge(3, 4);
    graph.add_edge(4, 2);
    REQUIRE(graph.edge_count() == 5);

    graph.remove_vertex(3);

    REQUIRE_FALSE(graph.contains_vertex(3));
    REQUIRE(graph.vertex_count() == 3);
    REQUIRE(graph.edge_count() == 2);
    REQUIRE(graph.contains_edge(1, 2));
    REQUIRE(graph.contains_edge(4, 2));
    REQUIRE_FALSE(graph.contains_edge(2, 3));
    REQUIRE_FALSE(graph.contains_edge(3, 1));
    REQUIRE_FALSE(graph.contains_edge(3, 4));

    graph.add_edge(1, 4);
    REQUIRE(graph.contains_edge(1, 4));

    graph.add_vertex(5);
    graph.add_edge(4, 5);
    REQUIRE(graph.contains_edge(4, 5));

    REQUIRE_THROWS_AS(graph.remove_vertex(3), VertexNotFoundException);
}

TEST_CASE("Directed graph clears its content", "[graph]") {
    DirectedGraph<int> graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    graph.clear();

    REQUIRE(graph.empty());
    REQUIRE(graph.vertex_count() == 0);
    REQUIRE(graph.edge_count() == 0);
    REQUIRE_FALSE(graph.contains_vertex(1));
    REQUIRE_FALSE(graph.contains_edge(1, 2));

    graph.add_vertex(7);
    REQUIRE(graph.contains_vertex(7));
    REQUIRE(graph.vertex_count() == 1);
}

TEST_CASE("Directed graph copies deeply", "[graph][copy]") {
    DirectedGraph<std::string> original;
    original.add_vertex("a");
    original.add_vertex("b");
    original.add_edge("a", "b");

    DirectedGraph<std::string> copy(original);
    copy.add_vertex("c");
    copy.add_edge("b", "c");

    REQUIRE(original.vertex_count() == 2);
    REQUIRE(original.edge_count() == 1);
    REQUIRE_FALSE(original.contains_vertex("c"));
    REQUIRE_FALSE(original.contains_edge("b", "c"));
    REQUIRE(copy.vertex_count() == 3);
    REQUIRE(copy.contains_edge("b", "c"));

    DirectedGraph<std::string> assigned;
    assigned.add_vertex("z");
    assigned.add_vertex("y");
    assigned.add_edge("z", "y");

    assigned = original;

    REQUIRE(assigned.vertex_count() == 2);
    REQUIRE(assigned.edge_count() == 1);
    REQUIRE(assigned.contains_vertex("a"));
    REQUIRE(assigned.contains_edge("a", "b"));
    REQUIRE_FALSE(assigned.contains_vertex("z"));

    assigned.remove_vertex("a");
    REQUIRE(original.contains_vertex("a"));

    DirectedGraph<std::string>& alias = original;
    original = alias;
    REQUIRE(original.vertex_count() == 2);
    REQUIRE(original.contains_edge("a", "b"));
}

TEST_CASE("Directed graph supports custom vertex types", "[graph]") {
    const Book first{"Альфа", "Автор", 2000, 100};
    const Book second{"Бета", "Автор", 2001, 200};
    const Book third{"Гамма", "Автор", 2002, 300};

    DirectedGraph<Book> graph;
    graph.add_vertex(first);
    graph.add_vertex(second);
    graph.add_vertex(third);

    graph.add_edge(first, second);
    graph.add_edge(second, third);

    REQUIRE(graph.contains_vertex(first));
    REQUIRE(graph.contains_edge(first, second));
    REQUIRE_FALSE(graph.contains_edge(second, first));

    graph.remove_vertex(second);

    REQUIRE_FALSE(graph.contains_vertex(second));
    REQUIRE(graph.vertex_count() == 2);
    REQUIRE(graph.edge_count() == 0);
}
