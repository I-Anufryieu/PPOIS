#include "catch.hpp"

#include "Book.hpp"
#include "DirectedGraph.hpp"
#include "Lab4Exceptions.hpp"

#include <initializer_list>
#include <iterator>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

namespace {

DirectedGraph<int> make_sample() {
    DirectedGraph<int> graph;
    for (const int value : {1, 2, 3, 4}) {
        graph.add_vertex(value);
    }
    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 3);
    graph.add_edge(3, 1);
    graph.add_edge(3, 4);
    return graph;
}

using IntGraph = DirectedGraph<int>;
using Edge = IntGraph::edge_type;
using Edges = std::vector<Edge>;

}

static_assert(std::is_same<std::iterator_traits<IntGraph::vertex_iterator>::iterator_category,
                           std::bidirectional_iterator_tag>::value,
              "vertex iterator must be bidirectional");
static_assert(std::is_same<std::iterator_traits<IntGraph::edge_iterator>::iterator_category,
                           std::bidirectional_iterator_tag>::value,
              "edge iterator must be bidirectional");
static_assert(std::is_same<std::iterator_traits<IntGraph::incident_edge_iterator>::iterator_category,
                           std::bidirectional_iterator_tag>::value,
              "incident iterator must be bidirectional");
static_assert(
    std::is_same<std::iterator_traits<IntGraph::adjacent_vertex_iterator>::iterator_category,
                 std::bidirectional_iterator_tag>::value,
    "adjacent iterator must be bidirectional");

TEST_CASE("Directed graph iterates vertices in insertion order", "[graph][iterator]") {
    IntGraph graph = make_sample();

    const std::vector<int> vertices(graph.begin(), graph.end());

    REQUIRE(vertices == std::vector<int>{1, 2, 3, 4});
    REQUIRE(std::distance(graph.begin(), graph.end()) == 4);
    REQUIRE(graph.begin() != graph.end());
    REQUIRE(*graph.begin() == 1);
    REQUIRE(*graph.begin().operator->() == 1);

    auto position = graph.begin();
    auto previous = position++;
    REQUIRE(*previous == 1);
    REQUIRE(*position == 2);

    auto current = position--;
    REQUIRE(*current == 2);
    REQUIRE(*position == 1);
}

TEST_CASE("Directed graph iterates vertices in reverse", "[graph][iterator][reverse]") {
    IntGraph graph = make_sample();

    const std::vector<int> reversed(graph.rbegin(), graph.rend());

    REQUIRE(reversed == std::vector<int>{4, 3, 2, 1});
}

TEST_CASE("Directed graph supports const vertex iteration", "[graph][iterator][const]") {
    IntGraph graph = make_sample();
    const IntGraph& const_graph = graph;

    const std::vector<int> vertices(const_graph.begin(), const_graph.end());
    const std::vector<int> reversed(const_graph.rbegin(), const_graph.rend());

    REQUIRE(vertices == std::vector<int>{1, 2, 3, 4});
    REQUIRE(reversed == std::vector<int>{4, 3, 2, 1});

    IntGraph::const_vertex_iterator converted = graph.begin();
    REQUIRE(*converted == 1);
}

TEST_CASE("Directed graph iterators are empty for an empty graph", "[graph][iterator]") {
    IntGraph graph;

    REQUIRE(graph.begin() == graph.end());
    REQUIRE(graph.rbegin() == graph.rend());
    REQUIRE(graph.edges_begin() == graph.edges_end());
    REQUIRE(graph.edges_rbegin() == graph.edges_rend());
}

TEST_CASE("Directed graph iterates all edges", "[graph][iterator]") {
    IntGraph graph = make_sample();

    const Edges edges(graph.edges_begin(), graph.edges_end());
    const Edges reversed(graph.edges_rbegin(), graph.edges_rend());

    REQUIRE(edges == Edges{{1, 2}, {1, 3}, {2, 3}, {3, 1}, {3, 4}});
    REQUIRE(reversed == Edges{{3, 4}, {3, 1}, {2, 3}, {1, 3}, {1, 2}});

    auto position = graph.edges_begin();
    const Edge first = *position++;
    REQUIRE(first == Edge{1, 2});
    REQUIRE(*position == Edge{1, 3});

    const Edge second = *position--;
    REQUIRE(second == Edge{1, 3});
    REQUIRE(*position == Edge{1, 2});
}

TEST_CASE("Directed graph supports const edge iteration", "[graph][iterator][const]") {
    IntGraph graph = make_sample();
    const IntGraph& const_graph = graph;

    const Edges edges(const_graph.edges_begin(), const_graph.edges_end());
    const Edges reversed(const_graph.edges_rbegin(), const_graph.edges_rend());

    REQUIRE(edges == Edges{{1, 2}, {1, 3}, {2, 3}, {3, 1}, {3, 4}});
    REQUIRE(reversed == Edges{{3, 4}, {3, 1}, {2, 3}, {1, 3}, {1, 2}});

    IntGraph::const_edge_iterator converted = graph.edges_begin();
    REQUIRE(*converted == Edge{1, 2});
}

TEST_CASE("Directed graph iterates incident edges", "[graph][iterator]") {
    IntGraph graph = make_sample();

    const Edges incident(graph.incident_edges_begin(3), graph.incident_edges_end(3));
    const Edges reversed(graph.incident_edges_rbegin(3), graph.incident_edges_rend(3));

    REQUIRE(incident == Edges{{3, 1}, {3, 4}, {1, 3}, {2, 3}});
    REQUIRE(reversed == Edges{{2, 3}, {1, 3}, {3, 4}, {3, 1}});

    auto position = graph.incident_edges_begin(3);
    const Edge first = *position++;
    REQUIRE(first == Edge{3, 1});
    REQUIRE(*position == Edge{3, 4});

    const Edge second = *position--;
    REQUIRE(second == Edge{3, 4});
    REQUIRE(*position == Edge{3, 1});
}

TEST_CASE("Directed graph supports const incident edge iteration", "[graph][iterator][const]") {
    IntGraph graph = make_sample();
    const IntGraph& const_graph = graph;

    const Edges incident(const_graph.incident_edges_begin(3), const_graph.incident_edges_end(3));
    const Edges reversed(const_graph.incident_edges_rbegin(3),
                         const_graph.incident_edges_rend(3));

    REQUIRE(incident == Edges{{3, 1}, {3, 4}, {1, 3}, {2, 3}});
    REQUIRE(reversed == Edges{{2, 3}, {1, 3}, {3, 4}, {3, 1}});

    IntGraph::const_incident_edge_iterator converted = graph.incident_edges_begin(3);
    REQUIRE(*converted == Edge{3, 1});
}

TEST_CASE("Directed graph iterates adjacent vertices", "[graph][iterator]") {
    IntGraph graph = make_sample();

    const std::vector<int> adjacent(graph.adjacent_vertices_begin(3),
                                    graph.adjacent_vertices_end(3));
    const std::vector<int> reversed(graph.adjacent_vertices_rbegin(3),
                                    graph.adjacent_vertices_rend(3));

    REQUIRE(adjacent == std::vector<int>{1, 4});
    REQUIRE(reversed == std::vector<int>{4, 1});

    const std::vector<int> none(graph.adjacent_vertices_begin(4),
                                graph.adjacent_vertices_end(4));
    REQUIRE(none.empty());

    auto position = graph.adjacent_vertices_begin(3);
    auto first = position++;
    REQUIRE(*first == 1);
    REQUIRE(*position == 4);
    REQUIRE(*position.operator->() == 4);

    auto second = position--;
    REQUIRE(*second == 4);
    REQUIRE(*position == 1);
}

TEST_CASE("Directed graph supports const adjacent vertex iteration", "[graph][iterator][const]") {
    IntGraph graph = make_sample();
    const IntGraph& const_graph = graph;

    const std::vector<int> adjacent(const_graph.adjacent_vertices_begin(3),
                                    const_graph.adjacent_vertices_end(3));
    const std::vector<int> reversed(const_graph.adjacent_vertices_rbegin(3),
                                    const_graph.adjacent_vertices_rend(3));

    REQUIRE(adjacent == std::vector<int>{1, 4});
    REQUIRE(reversed == std::vector<int>{4, 1});

    IntGraph::const_adjacent_vertex_iterator converted = graph.adjacent_vertices_begin(3);
    REQUIRE(*converted == 1);
}

TEST_CASE("Directed graph rejects incident and adjacent iteration over unknown vertices",
          "[graph][iterator][exceptions]") {
    IntGraph graph = make_sample();

    REQUIRE_THROWS_AS(graph.incident_edges_begin(99), VertexNotFoundException);
    REQUIRE_THROWS_AS(graph.incident_edges_end(99), VertexNotFoundException);
    REQUIRE_THROWS_AS(graph.adjacent_vertices_begin(99), VertexNotFoundException);
    REQUIRE_THROWS_AS(graph.adjacent_vertices_end(99), VertexNotFoundException);
}

TEST_CASE("Directed graph is printed through its iterators", "[graph][output]") {
    IntGraph graph = make_sample();
    std::ostringstream stream;

    stream << graph;

    REQUIRE(stream.str() == "V{1, 2, 3, 4} E{1 -> 2, 1 -> 3, 2 -> 3, 3 -> 1, 3 -> 4}");
}

TEST_CASE("Directed graph prints custom vertex types", "[graph][output]") {
    const Book first{"Альфа", "Автор", 2000, 100};
    const Book second{"Бета", "Автор", 2001, 200};

    DirectedGraph<Book> graph;
    graph.add_vertex(first);
    graph.add_vertex(second);
    graph.add_edge(first, second);

    std::ostringstream stream;
    stream << graph;

    const std::string text = stream.str();
    REQUIRE(text.find("Альфа") != std::string::npos);
    REQUIRE(text.find("Бета") != std::string::npos);
    REQUIRE(text.find("->") != std::string::npos);
}
