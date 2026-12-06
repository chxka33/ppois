#pragma once

#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>
#include <vector>

namespace lab4::sorting {

namespace detail {

template <typename Iterator>
using IsQuickRandomAccess = std::is_base_of<
    std::random_access_iterator_tag,
    typename std::iterator_traits<Iterator>::iterator_category>;

template <typename Compare, typename T>
using IsQuickComparator = std::is_invocable_r<bool, Compare&, const T&, const T&>;

}  // namespace detail

template <
    typename RandomIt,
    typename Compare = std::less<typename std::iterator_traits<RandomIt>::value_type>,
    typename = std::enable_if_t<
        detail::IsQuickRandomAccess<RandomIt>::value &&
        detail::IsQuickComparator<Compare, typename std::iterator_traits<RandomIt>::value_type>::value>>
void quicksort(RandomIt first, RandomIt last, Compare compare = Compare{});

template <
    typename T,
    typename Compare = std::less<T>,
    typename = std::enable_if_t<detail::IsQuickComparator<Compare, T>::value>>
void quicksort(T* array, std::size_t size, Compare compare = Compare{});

template <
    typename T,
    std::size_t ArraySize,
    typename Compare = std::less<T>,
    typename = std::enable_if_t<detail::IsQuickComparator<Compare, T>::value>>
void quicksort(T (&array)[ArraySize], Compare compare = Compare{});

template <
    typename T,
    typename Compare = std::less<T>,
    typename = std::enable_if_t<detail::IsQuickComparator<Compare, T>::value>>
void quicksort(std::vector<T>& values, Compare compare = Compare{});

}  // namespace lab4::sorting

#include "../../src/quicksort.tpp"
