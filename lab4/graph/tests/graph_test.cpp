#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "directed_graph.hpp"

namespace {

using IntGraph = lab4::graph::DirectedGraph<int>;
using StringGraph = lab4::graph::DirectedGraph<std::string>;
using lab4::graph::GraphException;

struct CustomNode {
    int id = 0;
    std::string label;

    bool operator==(const CustomNode& other) const noexcept {
        return id == other.id && label == other.label;
    }

    bool operator<(const CustomNode& other) const noexcept {
        if (id != other.id) {
            return id < other.id;
        }
        return label < other.label;
    }
};

std::ostream& operator<<(std::ostream& out, const CustomNode& node) {
    out << node.id << ":" << node.label;
    return out;
}

template <typename T>
std::size_t bruteForceEdgeDegree(
    const lab4::graph::DirectedGraph<T>& graph,
    const T& from,
    const T& to) {
    std::size_t count = 0;
    for (auto it = graph.edgesCBegin(); it != graph.edgesCEnd(); ++it) {
        if (it->first == from && it->second == to) {
            continue;
        }
        const bool sharesEndpoint =
            it->first == from || it->second == from ||
            it->first == to || it->second == to;
        if (sharesEndpoint) {
            ++count;
        }
    }
    return count;
}

IntGraph makeComplexGraph() {
    IntGraph graph;
    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.addVertex(vertex);
    }
    graph.addEdge(1, 2);
    graph.addEdge(2, 1);
    graph.addEdge(1, 1);
    graph.addEdge(2, 2);
    graph.addEdge(1, 3);
    graph.addEdge(4, 1);
    graph.addEdge(3, 4);
    return graph;
}

}  // namespace

TEST_CASE("DirectedGraph default construction, add/has/counts, and clear", "[graph]") {
    StringGraph graph;
    REQUIRE(graph.empty());
    REQUIRE(graph.vertexCount() == 0);
    REQUIRE(graph.edgeCount() == 0);
    REQUIRE_FALSE(graph.hasVertex("A"));
    REQUIRE_FALSE(graph.hasEdge("A", "B"));

    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B");
    graph.addEdge("B", "C");
    graph.addEdge("A", "A");

    REQUIRE_FALSE(graph.empty());
    REQUIRE(graph.vertexCount() == 3);
    REQUIRE(graph.edgeCount() == 3);
    REQUIRE(graph.hasVertex("A"));
    REQUIRE(graph.hasEdge("A", "B"));
    REQUIRE_FALSE(graph.hasEdge("B", "A"));
    REQUIRE(graph.hasEdge("A", "A"));

    graph.clear();
    REQUIRE(graph.empty());
    REQUIRE(graph.vertexCount() == 0);
    REQUIRE(graph.edgeCount() == 0);
}

TEST_CASE("DirectedGraph copy, move, assignment, and comparison operators", "[graph]") {
    IntGraph original;
    original.addVertex(1);
    original.addVertex(2);
    original.addVertex(3);
    original.addEdge(1, 2);
    original.addEdge(2, 3);

    IntGraph copied(original);
    REQUIRE(copied == original);
    REQUIRE_FALSE(copied != original);

    copied.addVertex(4);
    REQUIRE(original.vertexCount() == 3);
    REQUIRE(copied.vertexCount() == 4);
    REQUIRE(original < copied);
    REQUIRE(original <= copied);
    REQUIRE(copied > original);
    REQUIRE(copied >= original);

    IntGraph assigned;
    assigned = original;
    REQUIRE(assigned == original);
    assigned = assigned;
    REQUIRE(assigned == original);

    IntGraph reordered;
    reordered.addVertex(3);
    reordered.addVertex(1);
    reordered.addVertex(2);
    reordered.addEdge(2, 3);
    reordered.addEdge(1, 2);
    REQUIRE(reordered == original);
    REQUIRE(reordered <= original);
    REQUIRE(reordered >= original);

    IntGraph sameVerticesDifferentEdge;
    sameVerticesDifferentEdge.addVertex(1);
    sameVerticesDifferentEdge.addVertex(2);
    sameVerticesDifferentEdge.addVertex(3);
    sameVerticesDifferentEdge.addEdge(1, 3);
    sameVerticesDifferentEdge.addEdge(2, 3);
    REQUIRE(original < sameVerticesDifferentEdge);
    REQUIRE(sameVerticesDifferentEdge > original);

    IntGraph moved(std::move(copied));
    REQUIRE(moved.vertexCount() == 4);
    REQUIRE(copied.empty());

    IntGraph moveAssigned;
    moveAssigned = std::move(moved);
    REQUIRE(moveAssigned.vertexCount() == 4);
    REQUIRE(moved.empty());
}

TEST_CASE("DirectedGraph vertex and edge degrees match brute-force definitions", "[graph]") {
    const IntGraph graph = makeComplexGraph();
    REQUIRE(graph.inDegree(1) == 3);
    REQUIRE(graph.outDegree(1) == 3);
    REQUIRE(graph.vertexDegree(1) == 6);
    REQUIRE(graph.inDegree(2) == 2);
    REQUIRE(graph.outDegree(2) == 2);
    REQUIRE(graph.vertexDegree(2) == 4);

    for (auto it = graph.edgesCBegin(); it != graph.edgesCEnd(); ++it) {
        const std::size_t expected = bruteForceEdgeDegree(graph, it->first, it->second);
        REQUIRE(graph.edgeDegree(it->first, it->second) == expected);
    }

    IntGraph singleEdge;
    singleEdge.addVertex(10);
    singleEdge.addVertex(20);
    singleEdge.addEdge(10, 20);
    REQUIRE(singleEdge.edgeDegree(10, 20) == 0);
}

TEST_CASE("DirectedGraph vertex and edge removal by value and by iterator", "[graph]") {
    IntGraph graph = makeComplexGraph();
    graph.removeEdge(1, 1);
    REQUIRE_FALSE(graph.hasEdge(1, 1));
    REQUIRE(graph.inDegree(1) == 2);
    REQUIRE(graph.outDegree(1) == 2);

    graph.removeEdge(2, 1);
    REQUIRE_FALSE(graph.hasEdge(2, 1));
    REQUIRE(graph.edgeCount() == 5);

    graph.removeVertex(1);
    REQUIRE_FALSE(graph.hasVertex(1));
    REQUIRE(graph.vertexCount() == 3);
    REQUIRE(graph.edgeCount() == 2);
    REQUIRE(graph.hasEdge(2, 2));
    REQUIRE(graph.hasEdge(3, 4));

    auto edgeIt = graph.edgesBegin();
    edgeIt = graph.removeEdge(edgeIt);
    REQUIRE(graph.edgeCount() == 1);
    REQUIRE(edgeIt != graph.edgesEnd());

    edgeIt = graph.removeEdge(edgeIt);
    REQUIRE(graph.edgeCount() == 0);
    REQUIRE(edgeIt == graph.edgesEnd());

    auto vertexIt = graph.begin();
    vertexIt = graph.removeVertex(vertexIt);
    REQUIRE(graph.vertexCount() == 2);
    REQUIRE(*vertexIt == 3);

    graph.removeVertex(4);
    REQUIRE(graph.vertexCount() == 1);
    vertexIt = graph.removeVertex(graph.begin());
    REQUIRE(vertexIt == graph.end());
    REQUIRE(graph.empty());
}

TEST_CASE("DirectedGraph vertex and edge iterators (mutable, const, reverse)", "[graph][iterators]") {
    IntGraph graph;
    graph.addVertex(10);
    graph.addVertex(20);
    graph.addVertex(30);
    graph.addEdge(10, 20);
    graph.addEdge(10, 30);
    graph.addEdge(30, 10);

    static_assert(std::is_convertible_v<IntGraph::iterator, IntGraph::const_iterator>);
    static_assert(!std::is_convertible_v<IntGraph::const_iterator, IntGraph::iterator>);
    static_assert(std::is_convertible_v<IntGraph::edge_iterator, IntGraph::const_edge_iterator>);
    static_assert(std::is_convertible_v<IntGraph::reverse_edge_iterator, IntGraph::const_reverse_edge_iterator>);

    std::vector<int> rangeVertices;
    for (const int& vertex : graph) {
        rangeVertices.push_back(vertex);
    }
    REQUIRE(rangeVertices == std::vector<int>{10, 20, 30});

    std::vector<int> reverseVertices(graph.rbegin(), graph.rend());
    REQUIRE(reverseVertices == std::vector<int>{30, 20, 10});

    const IntGraph& constGraph = graph;
    std::vector<int> constVertices(constGraph.begin(), constGraph.end());
    std::vector<int> constReverseVertices(constGraph.crbegin(), constGraph.crend());
    REQUIRE(constVertices == std::vector<int>{10, 20, 30});
    REQUIRE(constReverseVertices == std::vector<int>{30, 20, 10});

    auto vIt = graph.begin();
    IntGraph::const_iterator cvIt = vIt;
    REQUIRE(vIt == cvIt);
    REQUIRE(*vIt++ == 10);
    REQUIRE(*vIt == 20);
    REQUIRE(*vIt-- == 20);
    REQUIRE(*vIt == 10);
    REQUIRE(vIt != graph.end());

    std::vector<std::pair<int, int>> forwardEdges;
    for (auto it = graph.edgesBegin(); it != graph.edgesEnd(); ++it) {
        forwardEdges.emplace_back(it->first, it->second);
    }
    std::vector<std::pair<int, int>> expectedEdges{{10, 20}, {10, 30}, {30, 10}};
    REQUIRE(forwardEdges == expectedEdges);

    std::vector<std::pair<int, int>> backwardEdges;
    for (auto rit = constGraph.edgesRBegin(); rit != constGraph.edgesREnd(); ++rit) {
        backwardEdges.emplace_back(rit->first, rit->second);
    }
    std::reverse(expectedEdges.begin(), expectedEdges.end());
    REQUIRE(backwardEdges == expectedEdges);

    auto rIt = graph.edgesRBegin();
    REQUIRE(rIt->first == 30);
    auto rItCopy = rIt++;
    REQUIRE(rItCopy->first == 30);
    REQUIRE(rIt->second == 30);
    --rIt;
    REQUIRE(rIt == graph.edgesRBegin());
    ++rIt;
    REQUIRE(rIt->second == 30);
    REQUIRE(rIt-- != graph.edgesRBegin());
    REQUIRE(rIt == graph.edgesRBegin());
    REQUIRE_THROWS_AS(--graph.edgesRBegin(), GraphException);

    auto eIt = graph.edgesEnd();
    --eIt;
    REQUIRE(eIt->first == 30);
    eIt--;
    REQUIRE(eIt->second == 30);
    eIt++;
    REQUIRE(eIt->first == 30);
}

TEST_CASE("DirectedGraph incident edge and adjacent vertex iterators", "[graph][iterators]") {
    IntGraph graph = makeComplexGraph();
    const IntGraph& constGraph = graph;

    std::vector<std::pair<int, int>> incidentForward;
    for (auto it = graph.incidentBegin(1); it != graph.incidentEnd(1); ++it) {
        incidentForward.emplace_back(it->first, it->second);
    }
    const std::vector<std::pair<int, int>> expectedIncident{
        {1, 2}, {1, 1}, {1, 3}, {2, 1}, {4, 1},
    };
    REQUIRE(incidentForward == expectedIncident);

    std::vector<std::pair<int, int>> incidentReverse;
    for (auto rit = constGraph.incidentRBegin(1); rit != constGraph.incidentREnd(1); ++rit) {
        incidentReverse.emplace_back(rit->first, rit->second);
    }
    std::reverse(incidentReverse.begin(), incidentReverse.end());
    REQUIRE(incidentReverse == expectedIncident);

    std::vector<int> adjacentForward;
    for (auto it = graph.adjacentBegin(1); it != graph.adjacentEnd(1); ++it) {
        adjacentForward.push_back(*it);
    }
    const std::vector<int> expectedAdjacent{2, 1, 3, 4};
    REQUIRE(adjacentForward == expectedAdjacent);

    std::vector<int> adjacentReverse(
        constGraph.adjacentCRBegin(1),
        constGraph.adjacentCREnd(1));
    std::reverse(adjacentReverse.begin(), adjacentReverse.end());
    REQUIRE(adjacentReverse == expectedAdjacent);

    graph.addVertex(99);
    REQUIRE(graph.incidentBegin(99) == graph.incidentEnd(99));
    REQUIRE(graph.adjacentBegin(99) == graph.adjacentEnd(99));

    graph.addVertex(50);
    graph.addEdge(99, 50);
    std::vector<std::pair<int, int>> incomingOnly(
        constGraph.incidentCBegin(50),
        constGraph.incidentCEnd(50));
    REQUIRE(incomingOnly == std::vector<std::pair<int, int>>{{99, 50}});
    std::vector<int> incomingAdj(
        graph.adjacentRBegin(50),
        graph.adjacentREnd(50));
    REQUIRE(incomingAdj == std::vector<int>{99});

    auto incIt = graph.incidentEnd(50);
    --incIt;
    REQUIRE(incIt->first == 99);
    REQUIRE(incIt->second == 50);
    auto adjIt = graph.adjacentEnd(50);
    --adjIt;
    REQUIRE(*adjIt == 99);
}

TEST_CASE("DirectedGraph stream output uses iterators and supports custom types", "[graph]") {
    StringGraph emptyGraph;
    std::ostringstream emptyStream;
    emptyStream << emptyGraph;
    REQUIRE(emptyStream.str() == "DirectedGraph (vertices: 0, edges: 0)\n  Vertices: []\n  Edges: []");

    StringGraph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addEdge("A", "B");
    std::ostringstream output;
    output << graph;
    REQUIRE(output.str() ==
            "DirectedGraph (vertices: 2, edges: 1)\n  Vertices: [A, B]\n  Edges: [A -> B]");

    lab4::graph::DirectedGraph<CustomNode> customGraph;
    const CustomNode alpha{1, "Alpha"};
    const CustomNode beta{2, "Beta"};
    customGraph.addVertex(alpha);
    customGraph.addVertex(beta);
    customGraph.addEdge(alpha, beta);
    REQUIRE(customGraph.hasEdge(alpha, beta));
    REQUIRE(customGraph.vertexDegree(alpha) == 1);
    REQUIRE(customGraph.edgeDegree(alpha, beta) == 0);
}

TEST_CASE("DirectedGraph throws GraphException on invalid operations and iterators", "[graph][exceptions]") {
    IntGraph emptyGraph;
    REQUIRE_THROWS_AS(emptyGraph.removeVertex(1), GraphException);
    REQUIRE_THROWS_AS(emptyGraph.removeEdge(1, 2), GraphException);
    REQUIRE_THROWS_AS(emptyGraph.vertexDegree(1), GraphException);
    REQUIRE_THROWS_AS(emptyGraph.edgeDegree(1, 2), GraphException);
    REQUIRE_THROWS_AS(emptyGraph.incidentBegin(1), GraphException);
    REQUIRE_THROWS_AS(emptyGraph.adjacentBegin(1), GraphException);
    REQUIRE_THROWS_AS(*emptyGraph.end(), GraphException);
    REQUIRE_THROWS_AS(emptyGraph.end().operator->(), GraphException);
    REQUIRE_THROWS_AS(++emptyGraph.end(), GraphException);
    REQUIRE_THROWS_AS(--emptyGraph.end(), GraphException);
    REQUIRE_THROWS_AS(*emptyGraph.edgesEnd(), GraphException);
    REQUIRE_THROWS_AS(++emptyGraph.edgesEnd(), GraphException);
    REQUIRE_THROWS_AS(--emptyGraph.edgesEnd(), GraphException);

    IntGraph::iterator singularVertex;
    IntGraph::edge_iterator singularEdge;
    IntGraph::incident_edge_iterator singularIncident;
    IntGraph::adjacent_vertex_iterator singularAdjacent;
    REQUIRE_THROWS_AS(--singularVertex, GraphException);
    REQUIRE_THROWS_AS(--singularEdge, GraphException);
    REQUIRE_THROWS_AS(--singularIncident, GraphException);
    REQUIRE_THROWS_AS(--singularAdjacent, GraphException);

    IntGraph graph;
    graph.addVertex(1);
    graph.addVertex(2);
    REQUIRE_THROWS_AS(graph.addVertex(1), GraphException);
    REQUIRE_THROWS_AS(graph.addEdge(1, 3), GraphException);
    graph.addEdge(1, 2);
    REQUIRE_THROWS_AS(graph.addEdge(1, 2), GraphException);
    REQUIRE_THROWS_AS(graph.edgeDegree(2, 1), GraphException);
    REQUIRE_THROWS_AS(graph.removeEdge(2, 1), GraphException);

    REQUIRE_THROWS_AS(--graph.begin(), GraphException);
    REQUIRE_THROWS_AS(--graph.edgesBegin(), GraphException);
    REQUIRE_THROWS_AS(*graph.incidentEnd(1), GraphException);
    REQUIRE_THROWS_AS(++graph.incidentEnd(1), GraphException);
    REQUIRE_THROWS_AS(--graph.incidentBegin(1), GraphException);
    REQUIRE_THROWS_AS(*graph.adjacentEnd(1), GraphException);
    REQUIRE_THROWS_AS(graph.adjacentEnd(1).operator->(), GraphException);
    REQUIRE_THROWS_AS(++graph.adjacentEnd(1), GraphException);
    REQUIRE_THROWS_AS(--graph.adjacentBegin(1), GraphException);

    IntGraph other;
    other.addVertex(1);
    other.addVertex(2);
    other.addEdge(1, 2);
    REQUIRE_THROWS_AS(graph.removeVertex(graph.end()), GraphException);
    REQUIRE_THROWS_AS(graph.removeVertex(other.begin()), GraphException);
    REQUIRE_THROWS_AS(graph.removeEdge(graph.edgesEnd()), GraphException);
    REQUIRE_THROWS_AS(graph.removeEdge(other.edgesBegin()), GraphException);
}
