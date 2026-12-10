#pragma once

#include <cstddef>
#include <iosfwd>
#include <iterator>
#include <map>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T>
class DirectedGraph {
public:
    using value_type = T;
    using vertex_type = T;
    using edge_type = std::pair<T, T>;
    using size_type = std::size_t;

    template <bool IsConst>
    class basic_vertex_iterator {
    public:
        using graph_type = std::conditional_t<IsConst, const DirectedGraph, DirectedGraph>;
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = DirectedGraph::vertex_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = const value_type&;

        basic_vertex_iterator() = default;
        basic_vertex_iterator(graph_type* graph, size_type index)
            : graph_(graph), index_(index) {}

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        basic_vertex_iterator(const basic_vertex_iterator<OtherConst>& other)
            : graph_(other.graph_), index_(other.index_) {}

        reference operator*() const {
            return graph_->vertices_[index_];
        }

        pointer operator->() const {
            return &graph_->vertices_[index_];
        }

        basic_vertex_iterator& operator++() {
            ++index_;
            return *this;
        }

        basic_vertex_iterator operator++(int) {
            basic_vertex_iterator copy(*this);
            ++(*this);
            return copy;
        }

        basic_vertex_iterator& operator--() {
            --index_;
            return *this;
        }

        basic_vertex_iterator operator--(int) {
            basic_vertex_iterator copy(*this);
            --(*this);
            return copy;
        }

        bool operator==(const basic_vertex_iterator& other) const {
            return graph_ == other.graph_ && index_ == other.index_;
        }

        bool operator!=(const basic_vertex_iterator& other) const {
            return !(*this == other);
        }

    private:
        template <bool>
        friend class basic_vertex_iterator;

        graph_type* graph_ = nullptr;
        size_type index_ = 0;
    };

    template <bool IsConst>
    class basic_edge_iterator {
    public:
        using graph_type = std::conditional_t<IsConst, const DirectedGraph, DirectedGraph>;
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = DirectedGraph::edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = value_type;

        basic_edge_iterator() = default;
        basic_edge_iterator(graph_type* graph, size_type position)
            : graph_(graph), position_(position) {
            seek_forward();
        }

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        basic_edge_iterator(const basic_edge_iterator<OtherConst>& other)
            : graph_(other.graph_), position_(other.position_) {}

        reference operator*() const {
            const size_type size = graph_->vertices_.size();
            const size_type row = position_ / size;
            const size_type column = position_ % size;
            return value_type{graph_->vertices_[row], graph_->vertices_[column]};
        }

        basic_edge_iterator& operator++() {
            if (position_ < total()) {
                ++position_;
                seek_forward();
            }
            return *this;
        }

        basic_edge_iterator operator++(int) {
            basic_edge_iterator copy(*this);
            ++(*this);
            return copy;
        }

        basic_edge_iterator& operator--() {
            if (position_ > 0) {
                --position_;
                seek_backward();
            }
            return *this;
        }

        basic_edge_iterator operator--(int) {
            basic_edge_iterator copy(*this);
            --(*this);
            return copy;
        }

        bool operator==(const basic_edge_iterator& other) const {
            return graph_ == other.graph_ && position_ == other.position_;
        }

        bool operator!=(const basic_edge_iterator& other) const {
            return !(*this == other);
        }

    private:
        template <bool>
        friend class basic_edge_iterator;

        size_type total() const {
            const size_type size = graph_->vertices_.size();
            return size * size;
        }

        bool valid() const {
            const size_type size = graph_->vertices_.size();
            if (position_ >= size * size) {
                return false;
            }
            return graph_->adjacency_[position_ / size][position_ % size];
        }

        void seek_forward() {
            while (!valid() && position_ < total()) {
                ++position_;
            }
        }

        void seek_backward() {
            while (position_ > 0 && !valid()) {
                --position_;
            }
        }

        graph_type* graph_ = nullptr;
        size_type position_ = 0;
    };

    template <bool IsConst>
    class basic_incident_edge_iterator {
    public:
        using graph_type = std::conditional_t<IsConst, const DirectedGraph, DirectedGraph>;
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = DirectedGraph::edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = value_type;

        basic_incident_edge_iterator() = default;
        basic_incident_edge_iterator(graph_type* graph, size_type from, size_type position)
            : graph_(graph), from_(from), position_(position) {
            seek_forward();
        }

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        basic_incident_edge_iterator(const basic_incident_edge_iterator<OtherConst>& other)
            : graph_(other.graph_), from_(other.from_), position_(other.position_) {}

        reference operator*() const {
            const size_type size = graph_->vertices_.size();
            if (position_ < size) {
                return value_type{graph_->vertices_[from_], graph_->vertices_[position_]};
            }
            return value_type{graph_->vertices_[position_ - size], graph_->vertices_[from_]};
        }

        basic_incident_edge_iterator& operator++() {
            if (position_ < total()) {
                ++position_;
                seek_forward();
            }
            return *this;
        }

        basic_incident_edge_iterator operator++(int) {
            basic_incident_edge_iterator copy(*this);
            ++(*this);
            return copy;
        }

        basic_incident_edge_iterator& operator--() {
            if (position_ > 0) {
                --position_;
                seek_backward();
            }
            return *this;
        }

        basic_incident_edge_iterator operator--(int) {
            basic_incident_edge_iterator copy(*this);
            --(*this);
            return copy;
        }

        bool operator==(const basic_incident_edge_iterator& other) const {
            return graph_ == other.graph_ && from_ == other.from_ &&
                   position_ == other.position_;
        }

        bool operator!=(const basic_incident_edge_iterator& other) const {
            return !(*this == other);
        }

    private:
        template <bool>
        friend class basic_incident_edge_iterator;

        size_type total() const {
            return 2 * graph_->vertices_.size();
        }

        bool valid() const {
            const size_type size = graph_->vertices_.size();
            if (position_ >= total()) {
                return false;
            }
            if (position_ < size) {
                return graph_->adjacency_[from_][position_];
            }
            return graph_->adjacency_[position_ - size][from_];
        }

        void seek_forward() {
            while (!valid() && position_ < total()) {
                ++position_;
            }
        }

        void seek_backward() {
            while (position_ > 0 && !valid()) {
                --position_;
            }
        }

        graph_type* graph_ = nullptr;
        size_type from_ = 0;
        size_type position_ = 0;
    };

    template <bool IsConst>
    class basic_adjacent_vertex_iterator {
    public:
        using graph_type = std::conditional_t<IsConst, const DirectedGraph, DirectedGraph>;
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = DirectedGraph::vertex_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = const value_type&;

        basic_adjacent_vertex_iterator() = default;
        basic_adjacent_vertex_iterator(graph_type* graph, size_type from, size_type column)
            : graph_(graph), from_(from), column_(column) {
            seek_forward();
        }

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        basic_adjacent_vertex_iterator(const basic_adjacent_vertex_iterator<OtherConst>& other)
            : graph_(other.graph_), from_(other.from_), column_(other.column_) {}

        reference operator*() const {
            return graph_->vertices_[column_];
        }

        pointer operator->() const {
            return &graph_->vertices_[column_];
        }

        basic_adjacent_vertex_iterator& operator++() {
            if (column_ < total()) {
                ++column_;
                seek_forward();
            }
            return *this;
        }

        basic_adjacent_vertex_iterator operator++(int) {
            basic_adjacent_vertex_iterator copy(*this);
            ++(*this);
            return copy;
        }

        basic_adjacent_vertex_iterator& operator--() {
            if (column_ > 0) {
                --column_;
                seek_backward();
            }
            return *this;
        }

        basic_adjacent_vertex_iterator operator--(int) {
            basic_adjacent_vertex_iterator copy(*this);
            --(*this);
            return copy;
        }

        bool operator==(const basic_adjacent_vertex_iterator& other) const {
            return graph_ == other.graph_ && from_ == other.from_ &&
                   column_ == other.column_;
        }

        bool operator!=(const basic_adjacent_vertex_iterator& other) const {
            return !(*this == other);
        }

    private:
        template <bool>
        friend class basic_adjacent_vertex_iterator;

        size_type total() const {
            return graph_->vertices_.size();
        }

        bool valid() const {
            if (column_ >= total()) {
                return false;
            }
            return graph_->adjacency_[from_][column_];
        }

        void seek_forward() {
            while (!valid() && column_ < total()) {
                ++column_;
            }
        }

        void seek_backward() {
            while (column_ > 0 && !valid()) {
                --column_;
            }
        }

        graph_type* graph_ = nullptr;
        size_type from_ = 0;
        size_type column_ = 0;
    };

    using vertex_iterator = basic_vertex_iterator<false>;
    using const_vertex_iterator = basic_vertex_iterator<true>;
    using edge_iterator = basic_edge_iterator<false>;
    using const_edge_iterator = basic_edge_iterator<true>;
    using incident_edge_iterator = basic_incident_edge_iterator<false>;
    using const_incident_edge_iterator = basic_incident_edge_iterator<true>;
    using adjacent_vertex_iterator = basic_adjacent_vertex_iterator<false>;
    using const_adjacent_vertex_iterator = basic_adjacent_vertex_iterator<true>;
    using iterator = vertex_iterator;
    using const_iterator = const_vertex_iterator;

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

    size_type in_degree(const vertex_type& vertex) const;
    size_type out_degree(const vertex_type& vertex) const;
    size_type vertex_degree(const vertex_type& vertex) const;
    size_type edge_degree(const vertex_type& from, const vertex_type& to) const;

    void add_vertex(const vertex_type& vertex);
    void remove_vertex(const vertex_type& vertex);

    void add_edge(const vertex_type& from, const vertex_type& to);
    void remove_edge(const vertex_type& from, const vertex_type& to);

    vertex_iterator begin();
    vertex_iterator end();
    const_vertex_iterator begin() const;
    const_vertex_iterator end() const;
    std::reverse_iterator<vertex_iterator> rbegin();
    std::reverse_iterator<vertex_iterator> rend();
    std::reverse_iterator<const_vertex_iterator> rbegin() const;
    std::reverse_iterator<const_vertex_iterator> rend() const;

    edge_iterator edges_begin();
    edge_iterator edges_end();
    const_edge_iterator edges_begin() const;
    const_edge_iterator edges_end() const;
    std::reverse_iterator<edge_iterator> edges_rbegin();
    std::reverse_iterator<edge_iterator> edges_rend();
    std::reverse_iterator<const_edge_iterator> edges_rbegin() const;
    std::reverse_iterator<const_edge_iterator> edges_rend() const;

    incident_edge_iterator incident_edges_begin(const vertex_type& vertex);
    incident_edge_iterator incident_edges_end(const vertex_type& vertex);
    const_incident_edge_iterator incident_edges_begin(const vertex_type& vertex) const;
    const_incident_edge_iterator incident_edges_end(const vertex_type& vertex) const;
    std::reverse_iterator<incident_edge_iterator> incident_edges_rbegin(const vertex_type& vertex);
    std::reverse_iterator<incident_edge_iterator> incident_edges_rend(const vertex_type& vertex);
    std::reverse_iterator<const_incident_edge_iterator> incident_edges_rbegin(
        const vertex_type& vertex) const;
    std::reverse_iterator<const_incident_edge_iterator> incident_edges_rend(
        const vertex_type& vertex) const;

    adjacent_vertex_iterator adjacent_vertices_begin(const vertex_type& vertex);
    adjacent_vertex_iterator adjacent_vertices_end(const vertex_type& vertex);
    const_adjacent_vertex_iterator adjacent_vertices_begin(const vertex_type& vertex) const;
    const_adjacent_vertex_iterator adjacent_vertices_end(const vertex_type& vertex) const;
    std::reverse_iterator<adjacent_vertex_iterator> adjacent_vertices_rbegin(
        const vertex_type& vertex);
    std::reverse_iterator<adjacent_vertex_iterator> adjacent_vertices_rend(
        const vertex_type& vertex);
    std::reverse_iterator<const_adjacent_vertex_iterator> adjacent_vertices_rbegin(
        const vertex_type& vertex) const;
    std::reverse_iterator<const_adjacent_vertex_iterator> adjacent_vertices_rend(
        const vertex_type& vertex) const;

    vertex_iterator remove_vertex(vertex_iterator position);
    edge_iterator remove_edge(edge_iterator position);

    bool operator==(const DirectedGraph& other) const;
    bool operator!=(const DirectedGraph& other) const;
    bool operator<(const DirectedGraph& other) const;
    bool operator>(const DirectedGraph& other) const;
    bool operator<=(const DirectedGraph& other) const;
    bool operator>=(const DirectedGraph& other) const;

private:
    using edge_indices = std::pair<size_type, size_type>;
    using canonical_form = std::pair<std::vector<vertex_type>, std::vector<edge_indices>>;

    size_type index_of(const vertex_type& vertex) const;
    size_type in_degree_at(size_type index) const;
    size_type out_degree_at(size_type index) const;
    canonical_form canonical() const;

    std::vector<vertex_type> vertices_;
    std::vector<std::vector<bool>> adjacency_;
    std::map<vertex_type, size_type> indices_;
};

template <typename T>
std::ostream& operator<<(std::ostream& stream, const DirectedGraph<T>& graph);

#include "DirectedGraph.tpp"
