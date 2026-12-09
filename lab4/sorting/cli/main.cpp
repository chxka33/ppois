#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "model/book.hpp"
#include "sorting/quicksort.hpp"
#include "sorting/sorting_network.hpp"

namespace {

using lab4::sorting::Book;
using lab4::sorting::NetworkComparator;
using lab4::sorting::buildSortingNetwork;
using lab4::sorting::quicksort;
using lab4::sorting::sortingNetworkSort;

constexpr std::size_t kMaxDisplayedComparators = 32;
constexpr int kMaxInspectNetworkSize = 64;
constexpr std::size_t kComparatorsPerRow = 8;
constexpr int kSampleArraySize = 7;

enum class SortingMenuOption {
    Exit = 0,
    SortNumbersQuicksort = 1,
    SortNumbersNetwork = 2,
    SortStaticArrayDemo = 3,
    SortBooksDemo = 4,
    InspectNetwork = 5,
};

int readInt(const std::string& prompt, int fallbackValue = -1) {
    std::cout << prompt;
    int value = 0;
    if (!(std::cin >> value)) {
        if (!std::cin.eof()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        return fallbackValue;
    }
    return value;
}

std::vector<int> readIntVector() {
    const int count = readInt("Количество чисел: ", 0);
    std::vector<int> values;
    if (count <= 0) {
        return values;
    }
    std::cout << "Введите " << count << " целых чисел через пробел: ";
    values.reserve(static_cast<std::size_t>(count));
    for (int index = 0; index < count; ++index) {
        int element = 0;
        if (!(std::cin >> element)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        values.push_back(element);
    }
    return values;
}

template <typename Range>
void printSequence(const std::string& label, const Range& values) {
    std::cout << label << ": [";
    bool isFirst = true;
    for (const auto& item : values) {
        if (!isFirst) {
            std::cout << ", ";
        }
        isFirst = false;
        std::cout << item;
    }
    std::cout << "]\n";
}

void printBooks(const std::string& label, const std::vector<Book>& books) {
    std::cout << label << ":\n";
    for (const Book& book : books) {
        std::cout << "  " << book << "\n";
    }
}

std::vector<Book> createDemoBooks() {
    return {
        Book(204, "Clean Architecture", 4.6),
        Book(201, "Algorithms + Data Structures", 4.9),
        Book(203, "Design Patterns", 4.4),
        Book(205, "The Art of Computer Programming", 4.9),
        Book(202, "Effective Modern C++", 4.7),
    };
}

void runNumberQuicksortDemo() {
    std::vector<int> values = readIntVector();
    if (values.empty()) {
        std::cout << "Пустой ввод.\n";
        return;
    }
    printSequence("До сортировки", values);
    quicksort(values);
    printSequence("После Quicksort", values);
}

void runNumberNetworkSortDemo() {
    std::vector<int> values = readIntVector();
    if (values.empty()) {
        std::cout << "Пустой ввод.\n";
        return;
    }
    printSequence("До сортировки", values);
    sortingNetworkSort(values);
    printSequence("После Sorting Network", values);
}

void runStaticArraySortDemo() {
    int quickArray[kSampleArraySize] = {42, -5, 19, 0, 19, 8, -12};
    int networkArray[kSampleArraySize] = {42, -5, 19, 0, 19, 8, -12};

    printSequence("Исходный C-массив", quickArray);
    quicksort(quickArray, kSampleArraySize);
    printSequence("Quicksort (C-массив)", quickArray);

    sortingNetworkSort(networkArray);
    printSequence("Sorting Network (C-массив)", networkArray);

    sortingNetworkSort(networkArray, [](int left, int right) { return left > right; });
    printSequence("Sorting Network (по убыванию)", networkArray);
}

void runBookSortDemo() {
    std::vector<Book> quickBooks = createDemoBooks();
    std::vector<Book> networkBooks = quickBooks;
    std::vector<Book> byTitleBooks = quickBooks;

    printBooks("Исходный каталог книг", quickBooks);

    quicksort(quickBooks);
    printBooks("Quicksort (по рейтингу, названию, ID)", quickBooks);

    sortingNetworkSort(networkBooks);
    printBooks("Sorting Network (по рейтингу, названию, ID)", networkBooks);

    quicksort(byTitleBooks, [](const Book& left, const Book& right) {
        return left.title() < right.title();
    });
    printBooks("Quicksort (компаратор: по названию)", byTitleBooks);
}

void runInspectNetworkDemo() {
    const int size = readInt("Размер сортирующей сети (0-64): ", -1);
    if (size < 0 || size > kMaxInspectNetworkSize) {
        std::cout << "Некорректный размер.\n";
        return;
    }
    const std::vector<NetworkComparator> network =
        buildSortingNetwork(static_cast<std::size_t>(size));
    std::cout << "Компараторов для n = " << size << ": " << network.size() << "\n";
    const std::size_t limit = std::min(network.size(), kMaxDisplayedComparators);
    for (std::size_t index = 0; index < limit; ++index) {
        const NetworkComparator& comp = network[index];
        std::cout << "  (" << comp.firstIndex << ", " << comp.secondIndex << ")";
        if ((index + 1) % kComparatorsPerRow == 0 || index + 1 == limit) {
            std::cout << "\n";
        }
    }
    if (network.size() > limit) {
        std::cout << "  ... показано первых " << limit << " из " << network.size() << "\n";
    }
}

void printMenu() {
    std::cout << "\n=== Сортировка (Вариант 14: Quicksort & Sorting Networks) ===\n"
              << "1. Quicksort для вектора целых чисел\n"
              << "2. Sorting Network для вектора целых чисел\n"
              << "3. Демонстрация сортировки C-массивов и убывания\n"
              << "4. Демонстрация сортировки объектов Book\n"
              << "5. Показать структуру сортирующей сети\n"
              << "0. Выход\n";
}

}  // namespace

int main() {
    while (true) {
        printMenu();
        const int rawChoice = readInt("Выбор: ", static_cast<int>(SortingMenuOption::Exit));
        const auto choice = static_cast<SortingMenuOption>(rawChoice);

        switch (choice) {
            case SortingMenuOption::SortNumbersQuicksort:
                runNumberQuicksortDemo();
                break;
            case SortingMenuOption::SortNumbersNetwork:
                runNumberNetworkSortDemo();
                break;
            case SortingMenuOption::SortStaticArrayDemo:
                runStaticArraySortDemo();
                break;
            case SortingMenuOption::SortBooksDemo:
                runBookSortDemo();
                break;
            case SortingMenuOption::InspectNetwork:
                runInspectNetworkDemo();
                break;
            case SortingMenuOption::Exit:
                std::cout << "Завершение работы.\n";
                return 0;
            default:
                std::cout << "Неизвестный пункт меню.\n";
                break;
        }
        if (std::cin.eof()) {
            return 0;
        }
    }
}
