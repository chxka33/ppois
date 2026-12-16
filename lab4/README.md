# Лабораторная работа №4 (Вариант 14)

Проект разделён на два независимых CMake-подпроекта (`sorting` и `graph`), с разделением объявлений (`.hpp` в `include/`) и реализаций (`.tpp` / `.cpp` в `src/`), отдельными консольными интерфейсами (`cli/`) и модульными тестами Catch2 (`tests/`).

## Структура

```text
lab4/
├── README.md
├── sorting/
│   ├── CMakeLists.txt
│   ├── cli/
│   │   └── main.cpp
│   ├── include/
│   │   ├── model/
│   │   │   └── book.hpp
│   │   └── sorting/
│   │       ├── quicksort.hpp
│   │       └── sorting_network.hpp
│   ├── src/
│   │   ├── book.cpp
│   │   ├── quicksort.tpp
│   │   ├── sorting_network.cpp
│   │   └── sorting_network.tpp
│   └── tests/
│       ├── book_test.cpp
│       └── sorting_test.cpp
└── graph/
    ├── CMakeLists.txt
    ├── cli/
    │   └── main.cpp
    ├── include/
    │   └── directed_graph.hpp
    ├── src/
    │   └── directed_graph.tpp
    └── tests/
        └── graph_test.cpp
```

## Задание 1. Сортировка (`lab4/sorting`)
- **Quicksort** (`quicksort.hpp` / `quicksort.tpp`) — быстрая сортировка с выбором медианы из трёх, разбиением Хоара и рекурсией по меньшему подмассиву.
- **Sorting networks** (`sorting_network.hpp` / `sorting_network.cpp` / `sorting_network.tpp`) — оптимальные сети для `n = 2..8` и сеть чётно-нечётного слияния Бэтчера для произвольного `n`.
- Поддерживаются диапазоны итераторов произвольного доступа, указатель + размер (`T*, std::size_t`), фиксированные C-массивы (`T (&)[N]`), `std::vector<T>` и пользовательские компараторы.
- Пользовательский класс **`Book`** (`book.hpp` / `book.cpp`) для демонстрации сортировки объектов.

## Задание 2. Графы (`lab4/graph`)
- **`lab4::graph::DirectedGraph<T>`** (`directed_graph.hpp` / `directed_graph.tpp`) — ориентированный граф на основе **модифицированной структуры Вирта** (скрытые двусвязные узлы `Leader` с `Pred` и `Trail`, `inDegree`, `outDegree`, и дуговые узлы `Trailer`).
- Поддерживаются конструкторы по умолчанию/копирования/перемещения, деструктор, присваивание, `empty()`, `clear()`, операторы сравнения `==`, `!=`, `<`, `<=`, `>`, `>=` (независимо от порядка вставки), проверка наличия и подсчёт вершин/дуг, степени вершин и дуг, добавление/удаление по значению и по итератору, все 4 типа двунаправленных итераторов в обычной, `const`, `reverse` и `const_reverse` модификациях, `operator<<` через `std::for_each` и выброс `GraphException`.

## Сборка и запуск

### Подпроект `sorting`
```bash
cmake -S lab4/sorting -B lab4/sorting/build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build lab4/sorting/build --parallel
ctest --test-dir lab4/sorting/build --output-on-failure
./lab4/sorting/build/sorting_cli
```

### Подпроект `graph`
```bash
cmake -S lab4/graph -B lab4/graph/build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build lab4/graph/build --parallel
ctest --test-dir lab4/graph/build --output-on-failure
./lab4/graph/build/graph_cli
```

### Покрытие и статический анализ
```bash
cd lab4/sorting
gcovr -r . --gcov-executable "xcrun llvm-cov gcov" --filter 'src/' --print-summary --fail-under-line 90 build
"$(brew --prefix llvm)/bin/clang-tidy" -p build --checks='-*,clang-analyzer-*' --warnings-as-errors='clang-analyzer-*' src/book.cpp src/sorting_network.cpp cli/main.cpp

cd ../graph
gcovr -r . --gcov-executable "xcrun llvm-cov gcov" --filter 'src/' --print-summary --fail-under-line 90 build
"$(brew --prefix llvm)/bin/clang-tidy" -p build --checks='-*,clang-analyzer-*' --warnings-as-errors='clang-analyzer-*' cli/main.cpp
```
