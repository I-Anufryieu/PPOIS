#pragma once

#include <cstddef>
#include <map>
#include <utility>
#include <vector>

template <typename T>
class DirectedGraph {
public:
    using value_type = T;
    using vertex_type = T;
    using edge_type = std::pair<T, T>;
    using size_type = std::size_t;

    DirectedGraph() = default;
    DirectedGraph(const DirectedGraph& other) = default;
    ~DirectedGraph() = default;
    DirectedGraph& operator=(const DirectedGraph& other) = default;

    bool empty() const;
    void clear();

    bool contains_vertex(const vertex_type& vertex) const;
    bool contains_edge(const vertex_type& from, const vertex_type& to) const;

    size_type vertex_count() const;
    size_type edge_count() const;

    void add_vertex(const vertex_type& vertex);
    void remove_vertex(const vertex_type& vertex);

    void add_edge(const vertex_type& from, const vertex_type& to);
    void remove_edge(const vertex_type& from, const vertex_type& to);

private:
    size_type index_of(const vertex_type& vertex) const;

    std::vector<vertex_type> vertices_;
    std::vector<std::vector<bool>> adjacency_;
    std::map<vertex_type, size_type> indices_;
};

#include "DirectedGraph.tpp"
