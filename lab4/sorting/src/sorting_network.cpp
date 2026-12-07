#include "sorting/sorting_network.hpp"

#include <array>
#include <cstddef>
#include <vector>

namespace lab4::sorting {

namespace {

constexpr std::size_t kMinSortableSize = 2;

constexpr std::array<NetworkComparator, 1> kNetworkSize2{{
    {0, 1},
}};

constexpr std::array<NetworkComparator, 3> kNetworkSize3{{
    {0, 2}, {0, 1}, {1, 2},
}};

constexpr std::array<NetworkComparator, 5> kNetworkSize4{{
    {0, 2}, {1, 3}, {0, 1}, {2, 3}, {1, 2},
}};

constexpr std::array<NetworkComparator, 9> kNetworkSize5{{
    {0, 1}, {3, 4}, {2, 4}, {2, 3}, {0, 3}, {0, 2}, {1, 4}, {1, 3}, {1, 2},
}};

constexpr std::array<NetworkComparator, 12> kNetworkSize6{{
    {0, 5}, {1, 3}, {2, 4}, {1, 2}, {3, 4}, {0, 3}, {2, 5}, {0, 1}, {2, 3}, {4, 5}, {1, 2}, {3, 4},
}};

constexpr std::array<NetworkComparator, 16> kNetworkSize7{{
    {0, 6}, {2, 3}, {4, 5}, {0, 2}, {1, 4}, {3, 6}, {0, 1}, {2, 5},
    {3, 4}, {1, 2}, {4, 6}, {2, 3}, {4, 5}, {1, 2}, {3, 4}, {5, 6},
}};

constexpr std::array<NetworkComparator, 19> kNetworkSize8{{
    {0, 2}, {1, 3}, {4, 6}, {5, 7}, {0, 4}, {1, 5}, {2, 6}, {3, 7}, {0, 1}, {2, 3},
    {4, 5}, {6, 7}, {2, 4}, {3, 5}, {1, 4}, {3, 6}, {1, 2}, {3, 4}, {5, 6},
}};

template <std::size_t ComparatorCount>
std::vector<NetworkComparator> copyNetwork(
    const std::array<NetworkComparator, ComparatorCount>& source) {
    return std::vector<NetworkComparator>(source.begin(), source.end());
}

std::size_t nextPowerOfTwo(std::size_t value) {
    std::size_t power = 1;
    while (power < value) {
        power *= 2;
    }
    return power;
}

void appendIfInRange(
    std::vector<NetworkComparator>& network,
    std::size_t firstIndex,
    std::size_t secondIndex,
    std::size_t elementCount) {
    if (firstIndex < elementCount && secondIndex < elementCount) {
        network.push_back({firstIndex, secondIndex});
    }
}

void buildOddEvenMerge(
    std::vector<NetworkComparator>& network,
    std::size_t startIndex,
    std::size_t spanLength,
    std::size_t stride,
    std::size_t elementCount) {
    const std::size_t nextStride = stride * 2;
    if (nextStride < spanLength) {
        buildOddEvenMerge(network, startIndex, spanLength, nextStride, elementCount);
        buildOddEvenMerge(network, startIndex + stride, spanLength, nextStride, elementCount);
        for (std::size_t offset = stride; offset + stride < spanLength; offset += nextStride) {
            appendIfInRange(network, startIndex + offset, startIndex + offset + stride, elementCount);
        }
        return;
    }
    appendIfInRange(network, startIndex, startIndex + stride, elementCount);
}

void buildOddEvenMergeSort(
    std::vector<NetworkComparator>& network,
    std::size_t startIndex,
    std::size_t spanLength,
    std::size_t elementCount) {
    if (spanLength < kMinSortableSize) {
        return;
    }
    const std::size_t halfLength = spanLength / 2;
    buildOddEvenMergeSort(network, startIndex, halfLength, elementCount);
    buildOddEvenMergeSort(network, startIndex + halfLength, halfLength, elementCount);
    buildOddEvenMerge(network, startIndex, spanLength, 1, elementCount);
}

}  // namespace

bool NetworkComparator::operator==(const NetworkComparator& other) const noexcept {
    return firstIndex == other.firstIndex && secondIndex == other.secondIndex;
}

std::vector<NetworkComparator> buildOddEvenMergeNetwork(std::size_t elementCount) {
    std::vector<NetworkComparator> network;
    if (elementCount < kMinSortableSize) {
        return network;
    }
    const std::size_t paddedSize = nextPowerOfTwo(elementCount);
    buildOddEvenMergeSort(network, 0, paddedSize, elementCount);
    return network;
}

std::vector<NetworkComparator> buildSortingNetwork(std::size_t elementCount) {
    if (elementCount < kMinSortableSize) {
        return {};
    }
    switch (elementCount) {
        case 2:
            return copyNetwork(kNetworkSize2);
        case 3:
            return copyNetwork(kNetworkSize3);
        case 4:
            return copyNetwork(kNetworkSize4);
        case 5:
            return copyNetwork(kNetworkSize5);
        case 6:
            return copyNetwork(kNetworkSize6);
        case 7:
            return copyNetwork(kNetworkSize7);
        case 8:
            return copyNetwork(kNetworkSize8);
        default:
            return buildOddEvenMergeNetwork(elementCount);
    }
}

}  // namespace lab4::sorting
