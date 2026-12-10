#pragma once

template <typename Iterator, typename Compare>
void cocktail_sort(Iterator first, Iterator last, Compare compare);

template <typename Iterator>
void cocktail_sort(Iterator first, Iterator last);

template <typename Container, typename Compare>
void cocktail_sort(Container& container, Compare compare);

template <typename Container>
void cocktail_sort(Container& container);

#include "CocktailSort.tpp"
