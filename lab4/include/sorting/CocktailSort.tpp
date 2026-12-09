#pragma once

#include <algorithm>
#include <functional>
#include <iterator>
#include <utility>

namespace cocktail_detail {

template <typename Iterator>
using DifferenceType = typename std::iterator_traits<Iterator>::difference_type;

template <typename Iterator, typename Compare>
bool bubble_forward(Iterator first, DifferenceType<Iterator> left,
                    DifferenceType<Iterator> right, Compare compare) {
    bool swapped = false;
    for (DifferenceType<Iterator> index = left; index < right; ++index) {
        auto current = std::next(first, index);
        auto next = std::next(current);
        if (compare(*next, *current)) {
            std::iter_swap(current, next);
            swapped = true;
        }
    }
    return swapped;
}

template <typename Iterator, typename Compare>
bool bubble_backward(Iterator first, DifferenceType<Iterator> left,
                     DifferenceType<Iterator> right, Compare compare) {
    bool swapped = false;
    for (DifferenceType<Iterator> index = right; index > left; --index) {
        auto current = std::next(first, index);
        auto previous = std::prev(current);
        if (compare(*current, *previous)) {
            std::iter_swap(previous, current);
            swapped = true;
        }
    }
    return swapped;
}

}  // namespace cocktail_detail

template <typename Iterator, typename Compare>
void cocktail_sort(Iterator first, Iterator last, Compare compare) {
    using Difference = cocktail_detail::DifferenceType<Iterator>;

    const Difference length = std::distance(first, last);
    if (length < 2) {
        return;
    }

    Difference left = 0;
    Difference right = length - 1;

    while (left < right) {
        if (!cocktail_detail::bubble_forward(first, left, right, compare)) {
            return;
        }
        --right;
        if (left == right) {
            return;
        }
        if (!cocktail_detail::bubble_backward(first, left, right, compare)) {
            return;
        }
        ++left;
    }
}

template <typename Iterator>
void cocktail_sort(Iterator first, Iterator last) {
    cocktail_sort(first, last, std::less<>{});
}

template <typename Container, typename Compare>
void cocktail_sort(Container& container, Compare compare) {
    cocktail_sort(std::begin(container), std::end(container), compare);
}

template <typename Container>
void cocktail_sort(Container& container) {
    cocktail_sort(std::begin(container), std::end(container));
}
