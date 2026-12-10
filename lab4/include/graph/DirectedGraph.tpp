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
