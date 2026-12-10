#pragma once

template <typename Iterator, typename Compare>
void strand_sort(Iterator first, Iterator last, Compare compare);

template <typename Iterator>
void strand_sort(Iterator first, Iterator last);

template <typename Container, typename Compare>
void strand_sort(Container& container, Compare compare);

template <typename Container>
void strand_sort(Container& container);

#include "StrandSort.tpp"
