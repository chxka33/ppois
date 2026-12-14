#include <iostream>
#include <limits>
#include <string>

#include "directed_graph.hpp"

namespace {

using StringGraph = lab4::graph::DirectedGraph<std::string>;
using lab4::graph::GraphException;

enum class GraphMenuOption {
    Exit = 0,
    AddVertex = 1,
    AddEdge = 2,
    RemoveVertex = 3,
    RemoveEdge = 4,
    CheckPresence = 5,
    ShowDegrees = 6,
    PrintGraph = 7,
    TraverseIterators = 8,
    RemoveByIterator = 9,
    CompareAndCopyDemo = 10,
    ClearGraph = 11,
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

std::string readToken(const std::string& prompt) {
    std::cout << prompt;
    std::string token;
    if (!(std::cin >> token)) {
        return "";
    }
    return token;
}

StringGraph createDemoGraph() {
    StringGraph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addVertex("D");
    graph.addEdge("A", "B");
    graph.addEdge("A", "C");
    graph.addEdge("B", "D");
    graph.addEdge("C", "D");
    graph.addEdge("B", "A");
    return graph;
}

template <typename Iterator>
void printVerticesRange(const std::string& label, Iterator first, Iterator last) {
    std::cout << label << ": [";
    bool isFirst = true;
    for (Iterator iterator = first; iterator != last; ++iterator) {
        if (!isFirst) {
            std::cout << ", ";
        }
        isFirst = false;
        std::cout << *iterator;
    }
    std::cout << "]\n";
}

template <typename Iterator>
void printEdgesRange(const std::string& label, Iterator first, Iterator last) {
    std::cout << label << ": [";
    bool isFirst = true;
    for (Iterator iterator = first; iterator != last; ++iterator) {
        if (!isFirst) {
            std::cout << ", ";
        }
        isFirst = false;
        std::cout << iterator->first << " -> " << iterator->second;
    }
    std::cout << "]\n";
}

void checkPresenceInteractive(const StringGraph& graph) {
    const int mode = readInt("Проверить (1 - вершину, 2 - дугу): ", 0);
    if (mode == 1) {
        const std::string vertex = readToken("Вершина: ");
        std::cout << (graph.hasVertex(vertex) ? "Вершина найдена.\n" : "Вершина отсутствует.\n");
        return;
    }
    if (mode == 2) {
        const std::string from = readToken("Начало дуги: ");
        const std::string to = readToken("Конец дуги: ");
        std::cout << (graph.hasEdge(from, to) ? "Дуга найдена.\n" : "Дуга отсутствует.\n");
        return;
    }
    std::cout << "Неизвестный режим.\n";
}

void showDegreesInteractive(const StringGraph& graph) {
    const int mode = readInt("Степень (1 - вершины, 2 - дуги): ", 0);
    if (mode == 1) {
        const std::string vertex = readToken("Вершина: ");
        std::cout << "inDegree = " << graph.inDegree(vertex)
                  << ", outDegree = " << graph.outDegree(vertex)
                  << ", vertexDegree = " << graph.vertexDegree(vertex) << "\n";
        return;
    }
    if (mode == 2) {
        const std::string from = readToken("Начало дуги: ");
        const std::string to = readToken("Конец дуги: ");
        std::cout << "edgeDegree(" << from << " -> " << to << ") = "
                  << graph.edgeDegree(from, to) << "\n";
        return;
    }
    std::cout << "Неизвестный режим.\n";
}

void traverseIteratorsInteractive(const StringGraph& graph) {
    printVerticesRange("Вершины (прямой const)", graph.cbegin(), graph.cend());
    printVerticesRange("Вершины (обратный const)", graph.crbegin(), graph.crend());
    printEdgesRange("Дуги (прямой const)", graph.edgesCBegin(), graph.edgesCEnd());
    printEdgesRange("Дуги (обратный const)", graph.edgesCRBegin(), graph.edgesCREnd());

    if (graph.empty()) {
        return;
    }
    const std::string vertex = readToken("Вершина для инцидентных дуг и смежных вершин: ");
    printEdgesRange(
        "Инцидентные дуги (прямой)",
        graph.incidentCBegin(vertex),
        graph.incidentCEnd(vertex));
    printEdgesRange(
        "Инцидентные дуги (обратный)",
        graph.incidentCRBegin(vertex),
        graph.incidentCREnd(vertex));
    printVerticesRange(
        "Смежные вершины (прямой)",
        graph.adjacentCBegin(vertex),
        graph.adjacentCEnd(vertex));
    printVerticesRange(
        "Смежные вершины (обратный)",
        graph.adjacentCRBegin(vertex),
        graph.adjacentCREnd(vertex));
}

void removeByIteratorInteractive(StringGraph& graph) {
    const int mode = readInt("Удалить по итератору (1 - вершину, 2 - дугу): ", 0);
    if (mode == 1) {
        const std::string target = readToken("Вершина: ");
        for (auto it = graph.begin(); it != graph.end(); ++it) {
            if (*it == target) {
                graph.removeVertex(it);
                std::cout << "Вершина удалена через iterator.\n";
                return;
            }
        }
        std::cout << "Вершина не найдена.\n";
        return;
    }
    if (mode == 2) {
        const std::string from = readToken("Начало дуги: ");
        const std::string to = readToken("Конец дуги: ");
        for (auto it = graph.edgesBegin(); it != graph.edgesEnd(); ++it) {
            if (it->first == from && it->second == to) {
                graph.removeEdge(it);
                std::cout << "Дуга удалена через edge_iterator.\n";
                return;
            }
        }
        std::cout << "Дуга не найдена.\n";
        return;
    }
    std::cout << "Неизвестный режим.\n";
}

void compareAndCopyDemo(const StringGraph& graph) {
    StringGraph copiedGraph(graph);
    StringGraph assignedGraph;
    assignedGraph = graph;
    std::cout << "copied == original: " << (copiedGraph == graph ? "true" : "false") << "\n";
    std::cout << "assigned != original: " << (assignedGraph != graph ? "true" : "false") << "\n";

    copiedGraph.addVertex("Z_EXTRA");
    std::cout << "После добавления Z_EXTRA в копию:\n"
              << "  original < copied: " << (graph < copiedGraph ? "true" : "false") << "\n"
              << "  copied > original: " << (copiedGraph > graph ? "true" : "false") << "\n"
              << "  original <= copied: " << (graph <= copiedGraph ? "true" : "false") << "\n"
              << "  copied >= original: " << (copiedGraph >= graph ? "true" : "false") << "\n";
}

void dispatchMenuOption(StringGraph& graph, GraphMenuOption option) {
    switch (option) {
        case GraphMenuOption::AddVertex: {
            const std::string vertex = readToken("Имя вершины: ");
            if (!vertex.empty()) {
                graph.addVertex(vertex);
                std::cout << "Вершина добавлена.\n";
            }
            break;
        }
        case GraphMenuOption::AddEdge: {
            const std::string from = readToken("Начало дуги: ");
            const std::string to = readToken("Конец дуги: ");
            graph.addEdge(from, to);
            std::cout << "Дуга добавлена.\n";
            break;
        }
        case GraphMenuOption::RemoveVertex:
            graph.removeVertex(readToken("Удаляемая вершина: "));
            std::cout << "Вершина удалена.\n";
            break;
        case GraphMenuOption::RemoveEdge: {
            const std::string from = readToken("Начало дуги: ");
            const std::string to = readToken("Конец дуги: ");
            graph.removeEdge(from, to);
            std::cout << "Дуга удалена.\n";
            break;
        }
        case GraphMenuOption::CheckPresence:
            checkPresenceInteractive(graph);
            break;
        case GraphMenuOption::ShowDegrees:
            showDegreesInteractive(graph);
            break;
        case GraphMenuOption::PrintGraph:
            std::cout << graph << "\n";
            std::cout << "empty() = " << (graph.empty() ? "true" : "false") << "\n";
            break;
        case GraphMenuOption::TraverseIterators:
            traverseIteratorsInteractive(graph);
            break;
        case GraphMenuOption::RemoveByIterator:
            removeByIteratorInteractive(graph);
            break;
        case GraphMenuOption::CompareAndCopyDemo:
            compareAndCopyDemo(graph);
            break;
        case GraphMenuOption::ClearGraph:
            graph.clear();
            std::cout << "Граф очищен.\n";
            break;
        case GraphMenuOption::Exit:
            return;
        default:
            std::cout << "Неизвестный пункт меню.\n";
            break;
    }
}

void printMenu() {
    std::cout << "\n=== Ориентированный граф (модифицированная структура Вирта) ===\n"
              << "1. Добавить вершину\n"
              << "2. Добавить дугу\n"
              << "3. Удалить вершину\n"
              << "4. Удалить дугу\n"
              << "5. Проверить наличие вершины / дуги\n"
              << "6. Показать степени вершины / дуги\n"
              << "7. Вывести граф (operator<< + std::for_each)\n"
              << "8. Обход итераторами (прямой, обратный, const)\n"
              << "9. Удалить вершину / дугу по итератору\n"
              << "10. Демонстрация копирования, присваивания и сравнений\n"
              << "11. Очистить граф\n"
              << "0. Выход\n";
}

}  // namespace

int main() {
    StringGraph graph = createDemoGraph();
    while (true) {
        printMenu();
        const int rawChoice = readInt("Выбор: ", static_cast<int>(GraphMenuOption::Exit));
        const auto choice = static_cast<GraphMenuOption>(rawChoice);
        if (choice == GraphMenuOption::Exit) {
            std::cout << "Завершение работы.\n";
            return 0;
        }
        try {
            dispatchMenuOption(graph, choice);
        } catch (const GraphException& error) {
            std::cout << "Ошибка графа: " << error.what() << "\n";
        }
        if (std::cin.eof()) {
            return 0;
        }
    }
}
