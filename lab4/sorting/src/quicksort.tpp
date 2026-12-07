#pragma once

#include <utility>

namespace lab4::sorting {

namespace detail {

template <typename RandomIt, typename Compare>
RandomIt selectMedianOfThree(RandomIt first, RandomIt middle, RandomIt last, Compare& compare) {
    if (compare(*middle, *first)) {
        if (compare(*last, *middle)) {
            return middle;
        }
        return compare(*last, *first) ? last : first;
    }
    if (compare(*last, *middle)) {
        return compare(*last, *first) ? first : last;
    }
    return middle;
}

template <typename RandomIt, typename Compare>
RandomIt partitionHoare(RandomIt low, RandomIt high, Compare& compare) {
    using ValueType = typename std::iterator_traits<RandomIt>::value_type;
    const auto halfSpan = (high - low) / 2;
    const RandomIt medianIt = selectMedianOfThree(low, low + halfSpan, high, compare);
    ValueType pivotValue = *medianIt;

    RandomIt leftIt = low;
    RandomIt rightIt = high;
    while (true) {
        while (compare(*leftIt, pivotValue)) {
            ++leftIt;
        }
        while (compare(pivotValue, *rightIt)) {
            --rightIt;
        }
        if (leftIt >= rightIt) {
            return rightIt;
        }
        using std::swap;
        swap(*leftIt, *rightIt);
        ++leftIt;
        --rightIt;
    }
}

template <typename RandomIt, typename Compare>
void quicksortRange(RandomIt low, RandomIt high, Compare& compare) {
    while (low < high) {
        const RandomIt splitIt = partitionHoare(low, high, compare);
        const auto leftSize = splitIt - low;
        const auto rightSize = high - (splitIt + 1);
        if (leftSize < rightSize) {
            quicksortRange(low, splitIt, compare);
            low = splitIt + 1;
        } else {
            quicksortRange(splitIt + 1, high, compare);
            high = splitIt;
        }
    }
}

}  // namespace detail

template <typename RandomIt, typename Compare, typename>
void quicksort(RandomIt first, RandomIt last, Compare compare) {
    if (last - first <= 1) {
        return;
    }
    detail::quicksortRange(first, last - 1, compare);
}

template <typename T, typename Compare, typename>
void quicksort(T* array, std::size_t size, Compare compare) {
    if (array == nullptr || size <= 1) {
        return;
    }
    quicksort(array, array + size, compare);
}

template <typename T, std::size_t ArraySize, typename Compare, typename>
void quicksort(T (&array)[ArraySize], Compare compare) {
    quicksort(array, array + ArraySize, compare);
}

template <typename T, typename Compare, typename>
void quicksort(std::vector<T>& values, Compare compare) {
    quicksort(values.begin(), values.end(), compare);
}

}  // namespace lab4::sorting
