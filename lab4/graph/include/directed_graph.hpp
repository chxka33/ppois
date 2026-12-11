#pragma once

#include <cstddef>
#include <iterator>
#include <ostream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4::graph {

class GraphException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

namespace detail {

enum class TraversalMode {
    Vertices,
    Edges,
    IncidentEdges,
    AdjacentVertices,
};

}  // namespace detail

template <typename T>
class DirectedGraph {
public:
    using value_type = T;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using edge_type = std::pair<T, T>;

private:
    struct Leader;
    struct Trailer;

public:
    template <bool IsConst, detail::TraversalMode Mode>
    class GraphIterator {
    public:
        static constexpr bool kYieldsVertex =
            Mode == detail::TraversalMode::Vertices ||
            Mode == detail::TraversalMode::AdjacentVertices;

        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::conditional_t<kYieldsVertex, T, edge_type>;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = const value_type&;

        GraphIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        GraphIterator(const GraphIterator<OtherConst, Mode>& other) noexcept;

        reference operator*() const;
        pointer operator->() const;

        GraphIterator& operator++();
        GraphIterator operator++(int);
        GraphIterator& operator--();
        GraphIterator operator--(int);

        template <bool OtherConst>
        bool operator==(const GraphIterator<OtherConst, Mode>& other) const noexcept;

        template <bool OtherConst>
        bool operator!=(const GraphIterator<OtherConst, Mode>& other) const noexcept;

    private:
        friend class DirectedGraph;
        friend class GraphIterator<!IsConst, Mode>;

        GraphIterator(
            const DirectedGraph* graph,
            Leader* leader,
            Trailer* trailer = nullptr,
            bool inPredList = false) noexcept;

        void advanceLocal();
        void retreatLocal();

        const DirectedGraph* graph_ = nullptr;
        Leader* leader_ = nullptr;
        Trailer* trailer_ = nullptr;
        bool inPredList_ = false;
    };

    using iterator = GraphIterator<false, detail::TraversalMode::Vertices>;
    using const_iterator = GraphIterator<true, detail::TraversalMode::Vertices>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    using edge_iterator = GraphIterator<false, detail::TraversalMode::Edges>;
    using const_edge_iterator = GraphIterator<true, detail::TraversalMode::Edges>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;

    using incident_edge_iterator = GraphIterator<false, detail::TraversalMode::IncidentEdges>;
    using const_incident_edge_iterator = GraphIterator<true, detail::TraversalMode::IncidentEdges>;
    using reverse_incident_edge_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_reverse_incident_edge_iterator = std::reverse_iterator<const_incident_edge_iterator>;

    using adjacent_vertex_iterator = GraphIterator<false, detail::TraversalMode::AdjacentVertices>;
    using const_adjacent_vertex_iterator =
        GraphIterator<true, detail::TraversalMode::AdjacentVertices>;
    using reverse_adjacent_vertex_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_reverse_adjacent_vertex_iterator =
        std::reverse_iterator<const_adjacent_vertex_iterator>;

    DirectedGraph() noexcept = default;
    DirectedGraph(const DirectedGraph& other);
    DirectedGraph(DirectedGraph&& other) noexcept;
    ~DirectedGraph() noexcept;

    DirectedGraph& operator=(const DirectedGraph& other);
    DirectedGraph& operator=(DirectedGraph&& other) noexcept;

    bool empty() const noexcept;
    void clear() noexcept;

    bool hasVertex(const T& value) const noexcept;
    bool hasEdge(const T& from, const T& to) const noexcept;

    size_type vertexCount() const noexcept;
    size_type edgeCount() const noexcept;

    size_type inDegree(const T& value) const;
    size_type outDegree(const T& value) const;
    size_type vertexDegree(const T& value) const;
    size_type edgeDegree(const T& from, const T& to) const;

    void addVertex(const T& value);
    void addEdge(const T& from, const T& to);
    void removeVertex(const T& value);
    void removeEdge(const T& from, const T& to);

    iterator removeVertex(iterator position);
    edge_iterator removeEdge(edge_iterator position);

    iterator begin() noexcept;
    iterator end() noexcept;
    const_iterator begin() const noexcept;
    const_iterator end() const noexcept;
    const_iterator cbegin() const noexcept;
    const_iterator cend() const noexcept;
    reverse_iterator rbegin() noexcept;
    reverse_iterator rend() noexcept;
    const_reverse_iterator rbegin() const noexcept;
    const_reverse_iterator rend() const noexcept;
    const_reverse_iterator crbegin() const noexcept;
    const_reverse_iterator crend() const noexcept;

    edge_iterator edgesBegin() noexcept;
    edge_iterator edgesEnd() noexcept;
    const_edge_iterator edgesBegin() const noexcept;
    const_edge_iterator edgesEnd() const noexcept;
    const_edge_iterator edgesCBegin() const noexcept;
    const_edge_iterator edgesCEnd() const noexcept;
    reverse_edge_iterator edgesRBegin() noexcept;
    reverse_edge_iterator edgesREnd() noexcept;
    const_reverse_edge_iterator edgesRBegin() const noexcept;
    const_reverse_edge_iterator edgesREnd() const noexcept;
    const_reverse_edge_iterator edgesCRBegin() const noexcept;
    const_reverse_edge_iterator edgesCREnd() const noexcept;

    incident_edge_iterator incidentBegin(const T& vertex);
    incident_edge_iterator incidentEnd(const T& vertex);
    const_incident_edge_iterator incidentBegin(const T& vertex) const;
    const_incident_edge_iterator incidentEnd(const T& vertex) const;
    const_incident_edge_iterator incidentCBegin(const T& vertex) const;
    const_incident_edge_iterator incidentCEnd(const T& vertex) const;
    reverse_incident_edge_iterator incidentRBegin(const T& vertex);
    reverse_incident_edge_iterator incidentREnd(const T& vertex);
    const_reverse_incident_edge_iterator incidentRBegin(const T& vertex) const;
    const_reverse_incident_edge_iterator incidentREnd(const T& vertex) const;
    const_reverse_incident_edge_iterator incidentCRBegin(const T& vertex) const;
    const_reverse_incident_edge_iterator incidentCREnd(const T& vertex) const;

    adjacent_vertex_iterator adjacentBegin(const T& vertex);
    adjacent_vertex_iterator adjacentEnd(const T& vertex);
    const_adjacent_vertex_iterator adjacentBegin(const T& vertex) const;
    const_adjacent_vertex_iterator adjacentEnd(const T& vertex) const;
    const_adjacent_vertex_iterator adjacentCBegin(const T& vertex) const;
    const_adjacent_vertex_iterator adjacentCEnd(const T& vertex) const;
    reverse_adjacent_vertex_iterator adjacentRBegin(const T& vertex);
    reverse_adjacent_vertex_iterator adjacentREnd(const T& vertex);
    const_reverse_adjacent_vertex_iterator adjacentRBegin(const T& vertex) const;
    const_reverse_adjacent_vertex_iterator adjacentREnd(const T& vertex) const;
    const_reverse_adjacent_vertex_iterator adjacentCRBegin(const T& vertex) const;
    const_reverse_adjacent_vertex_iterator adjacentCREnd(const T& vertex) const;

    bool operator==(const DirectedGraph& other) const;
    bool operator!=(const DirectedGraph& other) const;
    bool operator<(const DirectedGraph& other) const;
    bool operator<=(const DirectedGraph& other) const;
    bool operator>(const DirectedGraph& other) const;
    bool operator>=(const DirectedGraph& other) const;

private:
    struct Trailer {
        Leader* vertex = nullptr;
        edge_type edge;
        Trailer* prev = nullptr;
        Trailer* next = nullptr;
    };

    struct Leader {
        T value;
        size_type inDegree = 0;
        size_type outDegree = 0;
        Trailer* predHead = nullptr;
        Trailer* predTail = nullptr;
        Trailer* trailHead = nullptr;
        Trailer* trailTail = nullptr;
        Leader* prev = nullptr;
        Leader* next = nullptr;

        explicit Leader(const T& vertexValue);
    };

    static void appendTrailer(
        Trailer*& head,
        Trailer*& tail,
        Leader* targetVertex,
        const edge_type& edge);
    static Trailer* findTrailer(Trailer* head, const Leader* targetVertex) noexcept;
    static void unlinkTrailer(Trailer*& head, Trailer*& tail, Trailer* node) noexcept;
    static void deleteTrailerList(Trailer*& head, Trailer*& tail) noexcept;

    static Leader* findNextWithEdges(Leader* start) noexcept;
    static Leader* findPrevWithEdges(Leader* start) noexcept;

    template <detail::TraversalMode Mode>
    static bool skipPredNode(const Leader* anchor, const Trailer* node) noexcept;

    template <detail::TraversalMode Mode>
    static Trailer* findPredForward(const Leader* anchor, Trailer* start) noexcept;

    template <detail::TraversalMode Mode>
    static Trailer* findPredBackward(const Leader* anchor, Trailer* start) noexcept;

    template <bool IsConst, detail::TraversalMode Mode>
    GraphIterator<IsConst, Mode> makeLocalBegin(const T& vertex) const;

    Leader* findLeader(const T& value) const noexcept;
    Leader* requireLeader(const T& value) const;

    void removeLeader(Leader* target) noexcept;
    void removeEdgeBetween(Leader* source, Leader* target);
    void copyFrom(const DirectedGraph& other);
    void swapWith(DirectedGraph& other) noexcept;

    std::vector<T> sortedVertices() const;
    std::vector<edge_type> sortedEdges() const;

    Leader* verticesHead_ = nullptr;
    Leader* verticesTail_ = nullptr;
    size_type vertexCount_ = 0;
    size_type edgeCount_ = 0;
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const DirectedGraph<T>& graph);

}  // namespace lab4::graph

#include "../src/directed_graph.tpp"
