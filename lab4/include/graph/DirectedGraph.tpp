#pragma once

#include "Lab4Exceptions.hpp"

#include <algorithm>
#include <cstddef>
#include <ostream>

template <typename T>
bool DirectedGraph<T>::empty() const {
    return vertices_.empty();
}

template <typename T>
void DirectedGraph<T>::clear() {
    vertices_.clear();
    adjacency_.clear();
    indices_.clear();
}

template <typename T>
bool DirectedGraph<T>::contains_vertex(const vertex_type& vertex) const {
    return indices_.find(vertex) != indices_.end();
}

template <typename T>
bool DirectedGraph<T>::contains_edge(const vertex_type& from, const vertex_type& to) const {
    const auto from_entry = indices_.find(from);
    if (from_entry == indices_.end()) {
        return false;
    }
    const auto to_entry = indices_.find(to);
    if (to_entry == indices_.end()) {
        return false;
    }
    return adjacency_[from_entry->second][to_entry->second];
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::vertex_count() const {
    return vertices_.size();
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::edge_count() const {
    size_type count = 0;
    for (const auto& row : adjacency_) {
        count += static_cast<size_type>(std::count(row.begin(), row.end(), true));
    }
    return count;
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::in_degree(const vertex_type& vertex) const {
    return in_degree_at(index_of(vertex));
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::out_degree(const vertex_type& vertex) const {
    return out_degree_at(index_of(vertex));
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::vertex_degree(const vertex_type& vertex) const {
    const size_type index = index_of(vertex);
    return in_degree_at(index) + out_degree_at(index);
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::edge_degree(
    const vertex_type& from, const vertex_type& to) const {
    const size_type from_index = index_of(from);
    const size_type to_index = index_of(to);
    if (!adjacency_[from_index][to_index]) {
        throw EdgeNotFoundException("Ребро не найдено в графе");
    }

    size_type count = 0;
    for (size_type row = 0; row < adjacency_.size(); ++row) {
        for (size_type column = 0; column < adjacency_.size(); ++column) {
            if (!adjacency_[row][column]) {
                continue;
            }
            if (row == from_index && column == to_index) {
                continue;
            }
            if (row == from_index || row == to_index ||
                column == from_index || column == to_index) {
                ++count;
            }
        }
    }
    return count;
}

template <typename T>
void DirectedGraph<T>::add_vertex(const vertex_type& vertex) {
    const auto inserted = indices_.emplace(vertex, vertices_.size());
    if (!inserted.second) {
        throw DuplicateVertexException("Вершина уже присутствует в графе");
    }
    vertices_.push_back(vertex);
    for (auto& row : adjacency_) {
        row.push_back(false);
    }
    adjacency_.emplace_back(vertices_.size(), false);
}

template <typename T>
void DirectedGraph<T>::remove_vertex(const vertex_type& vertex) {
    const size_type index = index_of(vertex);
    const auto offset = static_cast<std::ptrdiff_t>(index);

    adjacency_.erase(adjacency_.begin() + offset);
    for (auto& row : adjacency_) {
        row.erase(row.begin() + offset);
    }
    vertices_.erase(vertices_.begin() + offset);

    indices_.clear();
    for (size_type position = 0; position < vertices_.size(); ++position) {
        indices_.emplace(vertices_[position], position);
    }
}

template <typename T>
void DirectedGraph<T>::add_edge(const vertex_type& from, const vertex_type& to) {
    const size_type from_index = index_of(from);
    const size_type to_index = index_of(to);
    if (from_index == to_index) {
        throw LoopEdgeException("Петля не может соединять вершину саму с собой");
    }
    if (adjacency_[from_index][to_index]) {
        throw DuplicateEdgeException("Ребро уже присутствует в графе");
    }
    adjacency_[from_index][to_index] = true;
}

template <typename T>
void DirectedGraph<T>::remove_edge(const vertex_type& from, const vertex_type& to) {
    const size_type from_index = index_of(from);
    const size_type to_index = index_of(to);
    if (!adjacency_[from_index][to_index]) {
        throw EdgeNotFoundException("Ребро не найдено в графе");
    }
    adjacency_[from_index][to_index] = false;
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::index_of(const vertex_type& vertex) const {
    const auto entry = indices_.find(vertex);
    if (entry == indices_.end()) {
        throw VertexNotFoundException("Вершина не найдена в графе");
    }
    return entry->second;
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::in_degree_at(size_type index) const {
    size_type count = 0;
    for (const auto& row : adjacency_) {
        if (row[index]) {
            ++count;
        }
    }
    return count;
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::out_degree_at(size_type index) const {
    return static_cast<size_type>(std::count(adjacency_[index].begin(), adjacency_[index].end(), true));
}

template <typename T>
typename DirectedGraph<T>::canonical_form DirectedGraph<T>::canonical() const {
    std::vector<vertex_type> sorted_vertices = vertices_;
    std::sort(sorted_vertices.begin(), sorted_vertices.end());

    std::map<vertex_type, size_type> positions;
    for (size_type position = 0; position < sorted_vertices.size(); ++position) {
        positions.emplace(sorted_vertices[position], position);
    }

    std::vector<edge_indices> edges;
    edges.reserve(edge_count());
    for (size_type row = 0; row < adjacency_.size(); ++row) {
        for (size_type column = 0; column < adjacency_.size(); ++column) {
            if (!adjacency_[row][column]) {
                continue;
            }
            const size_type from = positions.at(vertices_[row]);
            const size_type to = positions.at(vertices_[column]);
            edges.emplace_back(from, to);
        }
    }
    std::sort(edges.begin(), edges.end());

    return std::make_pair(sorted_vertices, edges);
}

template <typename T>
bool DirectedGraph<T>::operator==(const DirectedGraph& other) const {
    return canonical() == other.canonical();
}

template <typename T>
bool DirectedGraph<T>::operator!=(const DirectedGraph& other) const {
    return !(*this == other);
}

template <typename T>
bool DirectedGraph<T>::operator<(const DirectedGraph& other) const {
    return canonical() < other.canonical();
}

template <typename T>
bool DirectedGraph<T>::operator>(const DirectedGraph& other) const {
    return other < *this;
}

template <typename T>
bool DirectedGraph<T>::operator<=(const DirectedGraph& other) const {
    return !(other < *this);
}

template <typename T>
bool DirectedGraph<T>::operator>=(const DirectedGraph& other) const {
    return !(*this < other);
}

template <typename T>
typename DirectedGraph<T>::vertex_iterator DirectedGraph<T>::begin() {
    return vertex_iterator(this, 0);
}

template <typename T>
typename DirectedGraph<T>::vertex_iterator DirectedGraph<T>::end() {
    return vertex_iterator(this, vertices_.size());
}

template <typename T>
typename DirectedGraph<T>::const_vertex_iterator DirectedGraph<T>::begin() const {
    return const_vertex_iterator(this, 0);
}

template <typename T>
typename DirectedGraph<T>::const_vertex_iterator DirectedGraph<T>::end() const {
    return const_vertex_iterator(this, vertices_.size());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::vertex_iterator> DirectedGraph<T>::rbegin() {
    return std::reverse_iterator<vertex_iterator>(end());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::vertex_iterator> DirectedGraph<T>::rend() {
    return std::reverse_iterator<vertex_iterator>(begin());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_vertex_iterator>
DirectedGraph<T>::rbegin() const {
    return std::reverse_iterator<const_vertex_iterator>(end());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_vertex_iterator>
DirectedGraph<T>::rend() const {
    return std::reverse_iterator<const_vertex_iterator>(begin());
}

template <typename T>
typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::edges_begin() {
    return edge_iterator(this, 0);
}

template <typename T>
typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::edges_end() {
    return edge_iterator(this, vertices_.size() * vertices_.size());
}

template <typename T>
typename DirectedGraph<T>::const_edge_iterator DirectedGraph<T>::edges_begin() const {
    return const_edge_iterator(this, 0);
}

template <typename T>
typename DirectedGraph<T>::const_edge_iterator DirectedGraph<T>::edges_end() const {
    return const_edge_iterator(this, vertices_.size() * vertices_.size());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::edge_iterator> DirectedGraph<T>::edges_rbegin() {
    return std::reverse_iterator<edge_iterator>(edges_end());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::edge_iterator> DirectedGraph<T>::edges_rend() {
    return std::reverse_iterator<edge_iterator>(edges_begin());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_edge_iterator>
DirectedGraph<T>::edges_rbegin() const {
    return std::reverse_iterator<const_edge_iterator>(edges_end());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_edge_iterator>
DirectedGraph<T>::edges_rend() const {
    return std::reverse_iterator<const_edge_iterator>(edges_begin());
}

template <typename T>
typename DirectedGraph<T>::incident_edge_iterator
DirectedGraph<T>::incident_edges_begin(const vertex_type& vertex) {
    return incident_edge_iterator(this, index_of(vertex), 0);
}

template <typename T>
typename DirectedGraph<T>::incident_edge_iterator
DirectedGraph<T>::incident_edges_end(const vertex_type& vertex) {
    return incident_edge_iterator(this, index_of(vertex), 2 * vertices_.size());
}

template <typename T>
typename DirectedGraph<T>::const_incident_edge_iterator
DirectedGraph<T>::incident_edges_begin(const vertex_type& vertex) const {
    return const_incident_edge_iterator(this, index_of(vertex), 0);
}

template <typename T>
typename DirectedGraph<T>::const_incident_edge_iterator
DirectedGraph<T>::incident_edges_end(const vertex_type& vertex) const {
    return const_incident_edge_iterator(this, index_of(vertex), 2 * vertices_.size());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::incident_edge_iterator>
DirectedGraph<T>::incident_edges_rbegin(const vertex_type& vertex) {
    return std::reverse_iterator<incident_edge_iterator>(incident_edges_end(vertex));
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::incident_edge_iterator>
DirectedGraph<T>::incident_edges_rend(const vertex_type& vertex) {
    return std::reverse_iterator<incident_edge_iterator>(incident_edges_begin(vertex));
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_incident_edge_iterator>
DirectedGraph<T>::incident_edges_rbegin(const vertex_type& vertex) const {
    return std::reverse_iterator<const_incident_edge_iterator>(incident_edges_end(vertex));
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_incident_edge_iterator>
DirectedGraph<T>::incident_edges_rend(const vertex_type& vertex) const {
    return std::reverse_iterator<const_incident_edge_iterator>(incident_edges_begin(vertex));
}

template <typename T>
typename DirectedGraph<T>::adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_begin(const vertex_type& vertex) {
    return adjacent_vertex_iterator(this, index_of(vertex), 0);
}

template <typename T>
typename DirectedGraph<T>::adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_end(const vertex_type& vertex) {
    return adjacent_vertex_iterator(this, index_of(vertex), vertices_.size());
}

template <typename T>
typename DirectedGraph<T>::const_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_begin(const vertex_type& vertex) const {
    return const_adjacent_vertex_iterator(this, index_of(vertex), 0);
}

template <typename T>
typename DirectedGraph<T>::const_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_end(const vertex_type& vertex) const {
    return const_adjacent_vertex_iterator(this, index_of(vertex), vertices_.size());
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::adjacent_vertex_iterator>
DirectedGraph<T>::adjacent_vertices_rbegin(const vertex_type& vertex) {
    return std::reverse_iterator<adjacent_vertex_iterator>(adjacent_vertices_end(vertex));
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::adjacent_vertex_iterator>
DirectedGraph<T>::adjacent_vertices_rend(const vertex_type& vertex) {
    return std::reverse_iterator<adjacent_vertex_iterator>(adjacent_vertices_begin(vertex));
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_adjacent_vertex_iterator>
DirectedGraph<T>::adjacent_vertices_rbegin(const vertex_type& vertex) const {
    return std::reverse_iterator<const_adjacent_vertex_iterator>(adjacent_vertices_end(vertex));
}

template <typename T>
std::reverse_iterator<typename DirectedGraph<T>::const_adjacent_vertex_iterator>
DirectedGraph<T>::adjacent_vertices_rend(const vertex_type& vertex) const {
    return std::reverse_iterator<const_adjacent_vertex_iterator>(adjacent_vertices_begin(vertex));
}

template <typename T>
typename DirectedGraph<T>::vertex_iterator
DirectedGraph<T>::remove_vertex(vertex_iterator position) {
    vertex_iterator found = begin();
    while (found != end() && !(found == position)) {
        ++found;
    }
    if (found == end()) {
        throw InvalidIteratorException("Итератор вершины не принадлежит этому графу");
    }
    const auto offset = std::distance(begin(), found);
    const size_type index = static_cast<size_type>(offset);
    remove_vertex(*found);
    return vertex_iterator(this, index);
}

template <typename T>
typename DirectedGraph<T>::edge_iterator
DirectedGraph<T>::remove_edge(edge_iterator position) {
    edge_iterator found = edges_begin();
    while (found != edges_end() && !(found == position)) {
        ++found;
    }
    if (found == edges_end()) {
        throw InvalidIteratorException("Итератор ребра не принадлежит этому графу");
    }
    const edge_type edge = *found;
    remove_edge(edge.first, edge.second);
    ++position;
    return position;
}

template <typename T>
std::ostream& operator<<(std::ostream& stream, const DirectedGraph<T>& graph) {
    stream << "V{";
    bool first = true;
    std::for_each(graph.begin(), graph.end(), [&stream, &first](const T& vertex) {
        if (!first) {
            stream << ", ";
        }
        stream << vertex;
        first = false;
    });
    stream << "} E{";
    first = true;
    std::for_each(graph.edges_begin(), graph.edges_end(),
                  [&stream, &first](const typename DirectedGraph<T>::edge_type& edge) {
        if (!first) {
            stream << ", ";
        }
        stream << edge.first << " -> " << edge.second;
        first = false;
    });
    stream << "}";
    return stream;
}
