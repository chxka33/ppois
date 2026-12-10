#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstddef>
#include <functional>
#include <random>
#include <string>
#include <vector>

#include "model/book.hpp"
#include "sorting/quicksort.hpp"
#include "sorting/sorting_network.hpp"

namespace {

using lab4::sorting::Book;
using lab4::sorting::NetworkComparator;
using lab4::sorting::buildOddEvenMergeNetwork;
using lab4::sorting::buildSortingNetwork;
using lab4::sorting::quicksort;
using lab4::sorting::sortingNetworkSort;

void verifyZeroOnePrinciple(
    const std::vector<NetworkComparator>& network,
    std::size_t elementCount) {
    const std::size_t totalPatterns = std::size_t{1} << elementCount;
    std::vector<int> values(elementCount);
    for (std::size_t mask = 0; mask < totalPatterns; ++mask) {
        for (std::size_t index = 0; index < elementCount; ++index) {
            values[index] = static_cast<int>((mask >> index) & std::size_t{1});
        }
        for (const NetworkComparator& comparator : network) {
            if (values[comparator.secondIndex] < values[comparator.firstIndex]) {
                std::swap(values[comparator.firstIndex], values[comparator.secondIndex]);
            }
        }
        REQUIRE(std::is_sorted(values.begin(), values.end()));
    }
}

std::vector<int> makeRandomVector(std::size_t size, int minValue, int maxValue, unsigned seed) {
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> distribution(minValue, maxValue);
    std::vector<int> values;
    values.reserve(size);
    for (std::size_t index = 0; index < size; ++index) {
        values.push_back(distribution(generator));
    }
    return values;
}

std::vector<Book> makeSampleBooks() {
    return {
        Book(3, "Gamma", 4.5),
        Book(1, "Alpha", 4.9),
        Book(4, "Alpha", 4.9),
        Book(2, "Beta", 3.8),
        Book(5, "Delta", 4.9),
    };
}

}  // namespace

TEST_CASE("Quicksort handles edge cases and built-in types", "[sorting][quicksort]") {
    std::vector<int> emptyValues;
    quicksort(emptyValues);
    REQUIRE(emptyValues.empty());

    std::vector<int> singleValue{42};
    quicksort(singleValue);
    REQUIRE(singleValue == std::vector<int>{42});

    std::vector<int> twoSorted{1, 2};
    quicksort(twoSorted);
    REQUIRE(twoSorted == std::vector<int>{1, 2});

    std::vector<int> twoReversed{2, 1};
    quicksort(twoReversed);
    REQUIRE(twoReversed == std::vector<int>{1, 2});

    std::vector<int> allEqual(15, 7);
    quicksort(allEqual);
    REQUIRE(allEqual == std::vector<int>(15, 7));

    std::vector<int> reversed{9, 8, 7, 6, 5, 4, 3, 2, 1, 0, -1};
    quicksort(reversed);
    REQUIRE(std::is_sorted(reversed.begin(), reversed.end()));

    std::vector<int> randomValues = makeRandomVector(500, -100, 100, 14U);
    std::vector<int> expected = randomValues;
    std::sort(expected.begin(), expected.end());
    quicksort(randomValues);
    REQUIRE(randomValues == expected);
}

TEST_CASE("Quicksort handles arrays, iterators, doubles, strings, and comparators", "[sorting][quicksort]") {
    int* nullArray = nullptr;
    quicksort(nullArray, 5);

    int rawArray[] = {12, -3, 7, 7, 0, 25, -10};
    constexpr std::size_t kRawSize = sizeof(rawArray) / sizeof(rawArray[0]);
    quicksort(rawArray, kRawSize);
    REQUIRE(std::is_sorted(rawArray, rawArray + kRawSize));

    int fixedArray[5] = {4, 1, 5, 2, 3};
    quicksort(fixedArray);
    REQUIRE(std::is_sorted(std::begin(fixedArray), std::end(fixedArray)));

    quicksort(fixedArray, std::greater<int>{});
    REQUIRE(std::is_sorted(std::begin(fixedArray), std::end(fixedArray), std::greater<int>{}));

    std::vector<double> doubles{3.14, -1.5, 2.71, 0.0, 2.71, -9.8};
    quicksort(doubles.begin(), doubles.end());
    REQUIRE(std::is_sorted(doubles.begin(), doubles.end()));

    std::vector<std::string> words{"pear", "apple", "orange", "banana", "apple"};
    quicksort(words);
    REQUIRE(std::is_sorted(words.begin(), words.end()));

    std::vector<int> medianCase{5, 1, 3, 2, 4, 6};
    quicksort(medianCase, [](int left, int right) { return left > right; });
    REQUIRE(medianCase == std::vector<int>{6, 5, 4, 3, 2, 1});
}

TEST_CASE("Sorting networks satisfy the zero-one principle for small and medium sizes", "[sorting][network]") {
    REQUIRE(buildSortingNetwork(0).empty());
    REQUIRE(buildSortingNetwork(1).empty());
    REQUIRE(buildOddEvenMergeNetwork(0).empty());
    REQUIRE(buildOddEvenMergeNetwork(1).empty());

    const NetworkComparator first{0, 1};
    const NetworkComparator same{0, 1};
    const NetworkComparator different{0, 2};
    REQUIRE(first == same);
    REQUIRE_FALSE(first == different);

    for (std::size_t size = 2; size <= 8; ++size) {
        verifyZeroOnePrinciple(buildSortingNetwork(size), size);
    }
    for (std::size_t size = 2; size <= 10; ++size) {
        verifyZeroOnePrinciple(buildOddEvenMergeNetwork(size), size);
    }
}

TEST_CASE("Sorting network sort works on vectors, arrays, non-powers-of-two, and comparators", "[sorting][network]") {
    std::vector<int> emptyValues;
    sortingNetworkSort(emptyValues);
    REQUIRE(emptyValues.empty());

    int* nullArray = nullptr;
    sortingNetworkSort(nullArray, 4);

    int rawArray[] = {10, -2, 8, 1, 8, 4, -5, 3, 0};
    constexpr std::size_t kRawSize = sizeof(rawArray) / sizeof(rawArray[0]);
    sortingNetworkSort(rawArray, kRawSize);
    REQUIRE(std::is_sorted(rawArray, rawArray + kRawSize));

    int fixedArray[6] = {6, 1, 4, 2, 5, 3};
    sortingNetworkSort(fixedArray);
    REQUIRE(std::is_sorted(std::begin(fixedArray), std::end(fixedArray)));

    sortingNetworkSort(fixedArray, std::greater<int>{});
    REQUIRE(std::is_sorted(std::begin(fixedArray), std::end(fixedArray), std::greater<int>{}));

    for (std::size_t size : {11U, 12U, 13U, 15U, 16U, 17U, 24U, 33U}) {
        std::vector<int> values = makeRandomVector(size, -50, 50, static_cast<unsigned>(size + 7U));
        std::vector<int> expected = values;
        std::sort(expected.begin(), expected.end());
        sortingNetworkSort(values);
        REQUIRE(values == expected);
    }

    std::vector<std::string> words{"delta", "alpha", "charlie", "bravo"};
    sortingNetworkSort(words.begin(), words.end());
    REQUIRE(words == std::vector<std::string>{"alpha", "bravo", "charlie", "delta"});
}

TEST_CASE("Quicksort and Sorting Network sort custom Book objects", "[sorting][book]") {
    std::vector<Book> quickBooks = makeSampleBooks();
    std::vector<Book> networkBooks = quickBooks;
    std::vector<Book> expected = quickBooks;
    std::sort(expected.begin(), expected.end());

    quicksort(quickBooks);
    sortingNetworkSort(networkBooks);
    REQUIRE(quickBooks == expected);
    REQUIRE(networkBooks == expected);

    quicksort(quickBooks, [](const Book& left, const Book& right) {
        return left.catalogId() < right.catalogId();
    });
    for (std::size_t index = 1; index < quickBooks.size(); ++index) {
        REQUIRE(quickBooks[index - 1].catalogId() <= quickBooks[index].catalogId());
    }
}
