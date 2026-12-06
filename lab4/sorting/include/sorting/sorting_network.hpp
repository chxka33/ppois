#pragma once

#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>
#include <vector>

namespace lab4::sorting {

struct NetworkComparator {
    std::size_t firstIndex;
    std::size_t secondIndex;

    bool operator==(const NetworkComparator& other) const noexcept;
};

std::vector<NetworkComparator> buildOddEvenMergeNetwork(std::size_t elementCount);

std::vector<NetworkComparator> buildSortingNetwork(std::size_t elementCount);

namespace detail {

template <typename Iterator>
using IsNetworkRandomAccess = std::is_base_of<
    std::random_access_iterator_tag,
    typename std::iterator_traits<Iterator>::iterator_category>;

template <typename Compare, typename T>
using IsNetworkComparator = std::is_invocable_r<bool, Compare&, const T&, const T&>;

}  // namespace detail

template <
    typename RandomIt,
    typename Compare = std::less<typename std::iterator_traits<RandomIt>::value_type>,
    typename = std::enable_if_t<
        detail::IsNetworkRandomAccess<RandomIt>::value &&
        detail::IsNetworkComparator<Compare, typename std::iterator_traits<RandomIt>::value_type>::value>>
void sortingNetworkSort(RandomIt first, RandomIt last, Compare compare = Compare{});

template <
    typename T,
    typename Compare = std::less<T>,
    typename = std::enable_if_t<detail::IsNetworkComparator<Compare, T>::value>>
void sortingNetworkSort(T* array, std::size_t size, Compare compare = Compare{});

template <
    typename T,
    std::size_t ArraySize,
    typename Compare = std::less<T>,
    typename = std::enable_if_t<detail::IsNetworkComparator<Compare, T>::value>>
void sortingNetworkSort(T (&array)[ArraySize], Compare compare = Compare{});

template <
    typename T,
    typename Compare = std::less<T>,
    typename = std::enable_if_t<detail::IsNetworkComparator<Compare, T>::value>>
void sortingNetworkSort(std::vector<T>& values, Compare compare = Compare{});

}  // namespace lab4::sorting

#include "../../src/sorting_network.tpp"
