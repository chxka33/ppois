#pragma once

#include <utility>

namespace lab4::sorting {

template <typename RandomIt, typename Compare, typename>
void sortingNetworkSort(RandomIt first, RandomIt last, Compare compare) {
    const auto signedSize = last - first;
    if (signedSize <= 1) {
        return;
    }
    const auto elementCount = static_cast<std::size_t>(signedSize);
    const std::vector<NetworkComparator> network = buildSortingNetwork(elementCount);

    using std::swap;
    for (const NetworkComparator& comparator : network) {
        RandomIt leftIt = first + static_cast<std::ptrdiff_t>(comparator.firstIndex);
        RandomIt rightIt = first + static_cast<std::ptrdiff_t>(comparator.secondIndex);
        if (compare(*rightIt, *leftIt)) {
            swap(*leftIt, *rightIt);
        }
    }
}

template <typename T, typename Compare, typename>
void sortingNetworkSort(T* array, std::size_t size, Compare compare) {
    if (array == nullptr || size <= 1) {
        return;
    }
    sortingNetworkSort(array, array + size, compare);
}

template <typename T, std::size_t ArraySize, typename Compare, typename>
void sortingNetworkSort(T (&array)[ArraySize], Compare compare) {
    sortingNetworkSort(array, array + ArraySize, compare);
}

template <typename T, typename Compare, typename>
void sortingNetworkSort(std::vector<T>& values, Compare compare) {
    sortingNetworkSort(values.begin(), values.end(), compare);
}

}  // namespace lab4::sorting
