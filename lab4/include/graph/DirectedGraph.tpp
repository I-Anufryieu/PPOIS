#pragma once

#include "Lab4Exceptions.hpp"

#include <algorithm>
#include <cstddef>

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
