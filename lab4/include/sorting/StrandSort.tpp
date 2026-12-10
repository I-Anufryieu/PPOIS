#pragma once

#include <algorithm>
#include <functional>
#include <iterator>
#include <vector>

namespace strand_detail {

template <typename Value, typename Compare>
std::vector<Value> extract_strand(std::vector<Value>& remaining, Compare compare) {
    std::vector<Value> strand;
    strand.push_back(remaining.front());
    remaining.erase(remaining.begin());

    auto current = remaining.begin();
    while (current != remaining.end()) {
        if (!compare(*current, strand.back())) {
            strand.push_back(*current);
            current = remaining.erase(current);
        }
        else ++current;
        
    }
    return strand;
}

template <typename Value, typename Compare>
std::vector<Value> merge_strands(const std::vector<Value>& left,
                                 const std::vector<Value>& right, Compare compare) {
    std::vector<Value> merged;
    merged.reserve(left.size() + right.size());

    auto left_item = left.begin();
    auto right_item = right.begin();
    while (left_item != left.end() && right_item != right.end()) {
        if (compare(*right_item, *left_item)) {
            merged.push_back(*right_item);
            ++right_item;
        } else {
            merged.push_back(*left_item);
            ++left_item;
        }
    }

    merged.insert(merged.end(), left_item, left.end());
    merged.insert(merged.end(), right_item, right.end());
    return merged;
}

}  

template <typename Iterator, typename Compare>
void strand_sort(Iterator first, Iterator last, Compare compare) {
    using Value = typename std::iterator_traits<Iterator>::value_type;

    std::vector<Value> remaining(first, last);
    std::vector<Value> result;

    while (!remaining.empty()) {
        std::vector<Value> strand = strand_detail::extract_strand(remaining, compare);
        result = strand_detail::merge_strands(result, strand, compare);
    }

    std::copy(result.begin(), result.end(), first);
}

template <typename Iterator>
void strand_sort(Iterator first, Iterator last) {
    strand_sort(first, last, std::less<>{});
}

template <typename Container, typename Compare>
void strand_sort(Container& container, Compare compare) {
    strand_sort(std::begin(container), std::end(container), compare);
}

template <typename Container>
void strand_sort(Container& container) {
    strand_sort(std::begin(container), std::end(container));
}
