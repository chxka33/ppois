#pragma once

#include <algorithm>
#include <utility>

namespace lab4::graph {

template <typename T>
DirectedGraph<T>::Leader::Leader(const T& vertexValue) : value(vertexValue) {}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
DirectedGraph<T>::GraphIterator<IsConst, Mode>::GraphIterator(
    const DirectedGraph* graph,
    Leader* leader,
    Trailer* trailer,
    bool inPredList) noexcept
    : graph_(graph), leader_(leader), trailer_(trailer), inPredList_(inPredList) {}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
template <bool OtherConst, typename>
DirectedGraph<T>::GraphIterator<IsConst, Mode>::GraphIterator(
    const GraphIterator<OtherConst, Mode>& other) noexcept
    : graph_(other.graph_),
      leader_(other.leader_),
      trailer_(other.trailer_),
      inPredList_(other.inPredList_) {}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
auto DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator*() const -> reference {
    if constexpr (Mode == detail::TraversalMode::Vertices) {
        if (leader_ == nullptr) {
            throw GraphException("Cannot dereference end vertex iterator");
        }
        return leader_->value;
    } else if constexpr (Mode == detail::TraversalMode::AdjacentVertices) {
        if (leader_ == nullptr || trailer_ == nullptr) {
            throw GraphException("Cannot dereference end adjacent iterator");
        }
        return trailer_->vertex->value;
    } else {
        if (leader_ == nullptr || trailer_ == nullptr) {
            throw GraphException("Cannot dereference end edge iterator");
        }
        return trailer_->edge;
    }
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
auto DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator->() const -> pointer {
    return &(**this);
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
void DirectedGraph<T>::GraphIterator<IsConst, Mode>::advanceLocal() {
    if (leader_ == nullptr || trailer_ == nullptr) {
        throw GraphException("Cannot increment end iterator");
    }
    if (!inPredList_) {
        if (trailer_->next != nullptr) {
            trailer_ = trailer_->next;
            return;
        }
        inPredList_ = true;
        trailer_ = findPredForward<Mode>(leader_, leader_->predHead);
        return;
    }
    trailer_ = findPredForward<Mode>(leader_, trailer_->next);
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
void DirectedGraph<T>::GraphIterator<IsConst, Mode>::retreatLocal() {
    if (leader_ == nullptr) {
        throw GraphException("Cannot decrement singular iterator");
    }
    if (inPredList_) {
        Trailer* start = (trailer_ == nullptr) ? leader_->predTail : trailer_->prev;
        Trailer* previous = findPredBackward<Mode>(leader_, start);
        if (previous != nullptr) {
            trailer_ = previous;
            return;
        }
        if (leader_->trailTail == nullptr) {
            throw GraphException("Cannot decrement begin iterator");
        }
        inPredList_ = false;
        trailer_ = leader_->trailTail;
        return;
    }
    if (trailer_ == nullptr || trailer_->prev == nullptr) {
        throw GraphException("Cannot decrement begin iterator");
    }
    trailer_ = trailer_->prev;
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
auto DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator++() -> GraphIterator& {
    if constexpr (Mode == detail::TraversalMode::Vertices) {
        if (leader_ == nullptr) {
            throw GraphException("Cannot increment end vertex iterator");
        }
        leader_ = leader_->next;
    } else if constexpr (Mode == detail::TraversalMode::Edges) {
        if (leader_ == nullptr || trailer_ == nullptr) {
            throw GraphException("Cannot increment end edge iterator");
        }
        if (trailer_->next != nullptr) {
            trailer_ = trailer_->next;
        } else {
            leader_ = findNextWithEdges(leader_->next);
            trailer_ = (leader_ != nullptr) ? leader_->trailHead : nullptr;
        }
    } else {
        advanceLocal();
    }
    return *this;
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
auto DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator++(int) -> GraphIterator {
    GraphIterator copy(*this);
    ++(*this);
    return copy;
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
auto DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator--() -> GraphIterator& {
    if constexpr (Mode == detail::TraversalMode::Vertices) {
        if (graph_ == nullptr) {
            throw GraphException("Cannot decrement singular vertex iterator");
        }
        Leader* previous = (leader_ == nullptr) ? graph_->verticesTail_ : leader_->prev;
        if (previous == nullptr) {
            throw GraphException("Cannot decrement begin vertex iterator");
        }
        leader_ = previous;
    } else if constexpr (Mode == detail::TraversalMode::Edges) {
        if (graph_ == nullptr) {
            throw GraphException("Cannot decrement singular edge iterator");
        }
        if (leader_ != nullptr && trailer_->prev != nullptr) {
            trailer_ = trailer_->prev;
        } else {
            Leader* start = (leader_ == nullptr) ? graph_->verticesTail_ : leader_->prev;
            Leader* prevLeader = findPrevWithEdges(start);
            if (prevLeader == nullptr) {
                throw GraphException("Cannot decrement begin edge iterator");
            }
            leader_ = prevLeader;
            trailer_ = prevLeader->trailTail;
        }
    } else {
        retreatLocal();
    }
    return *this;
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
auto DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator--(int) -> GraphIterator {
    GraphIterator copy(*this);
    --(*this);
    return copy;
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
template <bool OtherConst>
bool DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator==(
    const GraphIterator<OtherConst, Mode>& other) const noexcept {
    return graph_ == other.graph_ &&
           leader_ == other.leader_ &&
           trailer_ == other.trailer_ &&
           inPredList_ == other.inPredList_;
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
template <bool OtherConst>
bool DirectedGraph<T>::GraphIterator<IsConst, Mode>::operator!=(
    const GraphIterator<OtherConst, Mode>& other) const noexcept {
    return !(*this == other);
}

// --- Lifecycle ---

template <typename T>
DirectedGraph<T>::DirectedGraph(const DirectedGraph& other) {
    copyFrom(other);
}

template <typename T>
DirectedGraph<T>::DirectedGraph(DirectedGraph&& other) noexcept
    : verticesHead_(other.verticesHead_),
      verticesTail_(other.verticesTail_),
      vertexCount_(other.vertexCount_),
      edgeCount_(other.edgeCount_) {
    other.verticesHead_ = nullptr;
    other.verticesTail_ = nullptr;
    other.vertexCount_ = 0;
    other.edgeCount_ = 0;
}

template <typename T>
DirectedGraph<T>::~DirectedGraph() noexcept {
    clear();
}

template <typename T>
DirectedGraph<T>& DirectedGraph<T>::operator=(const DirectedGraph& other) {
    if (this != &other) {
        DirectedGraph copy(other);
        swapWith(copy);
    }
    return *this;
}

template <typename T>
DirectedGraph<T>& DirectedGraph<T>::operator=(DirectedGraph&& other) noexcept {
    if (this != &other) {
        clear();
        swapWith(other);
    }
    return *this;
}

// --- Private helpers ---

template <typename T>
void DirectedGraph<T>::appendTrailer(
    Trailer*& head,
    Trailer*& tail,
    Leader* targetVertex,
    const edge_type& edge) {
    auto* node = new Trailer{targetVertex, edge, tail, nullptr};
    (tail != nullptr ? tail->next : head) = node;
    tail = node;
}

template <typename T>
auto DirectedGraph<T>::findTrailer(Trailer* head, const Leader* targetVertex) noexcept -> Trailer* {
    for (Trailer* current = head; current != nullptr; current = current->next) {
        if (current->vertex == targetVertex) {
            return current;
        }
    }
    return nullptr;
}

template <typename T>
void DirectedGraph<T>::unlinkTrailer(Trailer*& head, Trailer*& tail, Trailer* node) noexcept {
    (node->prev != nullptr ? node->prev->next : head) = node->next;
    (node->next != nullptr ? node->next->prev : tail) = node->prev;
    delete node;
}

template <typename T>
void DirectedGraph<T>::deleteTrailerList(Trailer*& head, Trailer*& tail) noexcept {
    while (head != nullptr) {
        Trailer* nextNode = head->next;
        delete head;
        head = nextNode;
    }
    tail = nullptr;
}

template <typename T>
auto DirectedGraph<T>::findNextWithEdges(Leader* start) noexcept -> Leader* {
    for (Leader* current = start; current != nullptr; current = current->next) {
        if (current->trailHead != nullptr) {
            return current;
        }
    }
    return nullptr;
}

template <typename T>
auto DirectedGraph<T>::findPrevWithEdges(Leader* start) noexcept -> Leader* {
    for (Leader* current = start; current != nullptr; current = current->prev) {
        if (current->trailTail != nullptr) {
            return current;
        }
    }
    return nullptr;
}

template <typename T>
template <detail::TraversalMode Mode>
bool DirectedGraph<T>::skipPredNode(const Leader* anchor, const Trailer* node) noexcept {
    if constexpr (Mode == detail::TraversalMode::AdjacentVertices) {
        return node->vertex == anchor || findTrailer(anchor->trailHead, node->vertex) != nullptr;
    }
    return node->vertex == anchor;
}

template <typename T>
template <detail::TraversalMode Mode>
auto DirectedGraph<T>::findPredForward(const Leader* anchor, Trailer* start) noexcept -> Trailer* {
    for (Trailer* current = start; current != nullptr; current = current->next) {
        if (!skipPredNode<Mode>(anchor, current)) {
            return current;
        }
    }
    return nullptr;
}

template <typename T>
template <detail::TraversalMode Mode>
auto DirectedGraph<T>::findPredBackward(const Leader* anchor, Trailer* start) noexcept -> Trailer* {
    for (Trailer* current = start; current != nullptr; current = current->prev) {
        if (!skipPredNode<Mode>(anchor, current)) {
            return current;
        }
    }
    return nullptr;
}

template <typename T>
template <bool IsConst, detail::TraversalMode Mode>
auto DirectedGraph<T>::makeLocalBegin(const T& vertex) const -> GraphIterator<IsConst, Mode> {
    Leader* anchor = requireLeader(vertex);
    if (anchor->trailHead != nullptr) {
        return GraphIterator<IsConst, Mode>(this, anchor, anchor->trailHead, false);
    }
    return GraphIterator<IsConst, Mode>(
        this, anchor, findPredForward<Mode>(anchor, anchor->predHead), true);
}

template <typename T>
auto DirectedGraph<T>::findLeader(const T& value) const noexcept -> Leader* {
    for (Leader* current = verticesHead_; current != nullptr; current = current->next) {
        if (current->value == value) {
            return current;
        }
    }
    return nullptr;
}

template <typename T>
auto DirectedGraph<T>::requireLeader(const T& value) const -> Leader* {
    Leader* node = findLeader(value);
    if (node == nullptr) {
        throw GraphException("Vertex not found in graph");
    }
    return node;
}

template <typename T>
void DirectedGraph<T>::removeLeader(Leader* target) noexcept {
    while (target->trailHead != nullptr) {
        Trailer* node = target->trailHead;
        Leader* neighbor = node->vertex;
        if (neighbor != target) {
            Trailer* reverseNode = findTrailer(neighbor->predHead, target);
            if (reverseNode != nullptr) {
                unlinkTrailer(neighbor->predHead, neighbor->predTail, reverseNode);
            }
            --neighbor->inDegree;
        }
        --edgeCount_;
        unlinkTrailer(target->trailHead, target->trailTail, node);
    }
    while (target->predHead != nullptr) {
        Trailer* node = target->predHead;
        Leader* source = node->vertex;
        if (source != target) {
            Trailer* forwardNode = findTrailer(source->trailHead, target);
            if (forwardNode != nullptr) {
                unlinkTrailer(source->trailHead, source->trailTail, forwardNode);
            }
            --source->outDegree;
            --edgeCount_;
        }
        unlinkTrailer(target->predHead, target->predTail, node);
    }
    (target->prev != nullptr ? target->prev->next : verticesHead_) = target->next;
    (target->next != nullptr ? target->next->prev : verticesTail_) = target->prev;
    --vertexCount_;
    delete target;
}

template <typename T>
void DirectedGraph<T>::removeEdgeBetween(Leader* source, Leader* target) {
    Trailer* outNode = findTrailer(source->trailHead, target);
    if (outNode == nullptr) {
        throw GraphException("Edge not found in graph");
    }
    Trailer* inNode = findTrailer(target->predHead, source);
    unlinkTrailer(source->trailHead, source->trailTail, outNode);
    if (inNode != nullptr) {
        unlinkTrailer(target->predHead, target->predTail, inNode);
    }
    --source->outDegree;
    --target->inDegree;
    --edgeCount_;
}

template <typename T>
void DirectedGraph<T>::copyFrom(const DirectedGraph& other) {
    for (const Leader* current = other.verticesHead_; current != nullptr; current = current->next) {
        addVertex(current->value);
    }
    for (const Leader* source = other.verticesHead_; source != nullptr; source = source->next) {
        for (const Trailer* node = source->trailHead; node != nullptr; node = node->next) {
            addEdge(source->value, node->vertex->value);
        }
    }
}

template <typename T>
void DirectedGraph<T>::swapWith(DirectedGraph& other) noexcept {
    std::swap(verticesHead_, other.verticesHead_);
    std::swap(verticesTail_, other.verticesTail_);
    std::swap(vertexCount_, other.vertexCount_);
    std::swap(edgeCount_, other.edgeCount_);
}

template <typename T>
std::vector<T> DirectedGraph<T>::sortedVertices() const {
    std::vector<T> vertices(cbegin(), cend());
    std::sort(vertices.begin(), vertices.end());
    return vertices;
}

template <typename T>
std::vector<typename DirectedGraph<T>::edge_type> DirectedGraph<T>::sortedEdges() const {
    std::vector<edge_type> edges(edgesCBegin(), edgesCEnd());
    std::sort(edges.begin(), edges.end());
    return edges;
}

// --- Public operations ---

template <typename T>
bool DirectedGraph<T>::empty() const noexcept {
    return vertexCount_ == 0;
}

template <typename T>
void DirectedGraph<T>::clear() noexcept {
    while (verticesHead_ != nullptr) {
        Leader* nextNode = verticesHead_->next;
        deleteTrailerList(verticesHead_->predHead, verticesHead_->predTail);
        deleteTrailerList(verticesHead_->trailHead, verticesHead_->trailTail);
        delete verticesHead_;
        verticesHead_ = nextNode;
    }
    verticesTail_ = nullptr;
    vertexCount_ = 0;
    edgeCount_ = 0;
}

template <typename T>
bool DirectedGraph<T>::hasVertex(const T& value) const noexcept {
    return findLeader(value) != nullptr;
}

template <typename T>
bool DirectedGraph<T>::hasEdge(const T& from, const T& to) const noexcept {
    const Leader* source = findLeader(from);
    const Leader* target = findLeader(to);
    return source != nullptr && target != nullptr && findTrailer(source->trailHead, target) != nullptr;
}

template <typename T>
auto DirectedGraph<T>::vertexCount() const noexcept -> size_type {
    return vertexCount_;
}

template <typename T>
auto DirectedGraph<T>::edgeCount() const noexcept -> size_type {
    return edgeCount_;
}

template <typename T>
auto DirectedGraph<T>::inDegree(const T& value) const -> size_type {
    return requireLeader(value)->inDegree;
}

template <typename T>
auto DirectedGraph<T>::outDegree(const T& value) const -> size_type {
    return requireLeader(value)->outDegree;
}

template <typename T>
auto DirectedGraph<T>::vertexDegree(const T& value) const -> size_type {
    const Leader* node = requireLeader(value);
    return node->inDegree + node->outDegree;
}

template <typename T>
auto DirectedGraph<T>::edgeDegree(const T& from, const T& to) const -> size_type {
    const Leader* source = requireLeader(from);
    const Leader* target = requireLeader(to);
    if (findTrailer(source->trailHead, target) == nullptr) {
        throw GraphException("Edge not found in graph");
    }
    const size_type sourceDegree = source->inDegree + source->outDegree;
    if (source == target) {
        return sourceDegree - 2;
    }
    size_type overlap = 2;
    overlap += findTrailer(target->trailHead, source) != nullptr ? 1U : 0U;
    overlap += findTrailer(source->trailHead, source) != nullptr ? 1U : 0U;
    overlap += findTrailer(target->trailHead, target) != nullptr ? 1U : 0U;
    return sourceDegree + target->inDegree + target->outDegree - overlap;
}

template <typename T>
void DirectedGraph<T>::addVertex(const T& value) {
    if (hasVertex(value)) {
        throw GraphException("Vertex already exists in graph");
    }
    auto* node = new Leader(value);
    node->prev = verticesTail_;
    (verticesTail_ != nullptr ? verticesTail_->next : verticesHead_) = node;
    verticesTail_ = node;
    ++vertexCount_;
}

template <typename T>
void DirectedGraph<T>::addEdge(const T& from, const T& to) {
    Leader* source = requireLeader(from);
    Leader* target = requireLeader(to);
    if (findTrailer(source->trailHead, target) != nullptr) {
        throw GraphException("Edge already exists in graph");
    }
    const edge_type edge{source->value, target->value};
    appendTrailer(source->trailHead, source->trailTail, target, edge);
    appendTrailer(target->predHead, target->predTail, source, edge);
    ++source->outDegree;
    ++target->inDegree;
    ++edgeCount_;
}

template <typename T>
void DirectedGraph<T>::removeVertex(const T& value) {
    removeLeader(requireLeader(value));
}

template <typename T>
void DirectedGraph<T>::removeEdge(const T& from, const T& to) {
    removeEdgeBetween(requireLeader(from), requireLeader(to));
}

template <typename T>
auto DirectedGraph<T>::removeVertex(iterator position) -> iterator {
    if (position.graph_ != this || position.leader_ == nullptr) {
        throw GraphException("Invalid vertex iterator for removal");
    }
    iterator nextPosition = position;
    ++nextPosition;
    removeLeader(position.leader_);
    return nextPosition;
}

template <typename T>
auto DirectedGraph<T>::removeEdge(edge_iterator position) -> edge_iterator {
    if (position.graph_ != this || position.leader_ == nullptr || position.trailer_ == nullptr) {
        throw GraphException("Invalid edge iterator for removal");
    }
    edge_iterator nextPosition = position;
    ++nextPosition;
    removeEdgeBetween(position.leader_, position.trailer_->vertex);
    return nextPosition;
}

// --- Iterator factories ---

template <typename T>
auto DirectedGraph<T>::begin() noexcept -> iterator { return iterator(this, verticesHead_); }
template <typename T>
auto DirectedGraph<T>::end() noexcept -> iterator { return iterator(this, nullptr); }
template <typename T>
auto DirectedGraph<T>::begin() const noexcept -> const_iterator { return const_iterator(this, verticesHead_); }
template <typename T>
auto DirectedGraph<T>::end() const noexcept -> const_iterator { return const_iterator(this, nullptr); }
template <typename T>
auto DirectedGraph<T>::cbegin() const noexcept -> const_iterator { return begin(); }
template <typename T>
auto DirectedGraph<T>::cend() const noexcept -> const_iterator { return end(); }
template <typename T>
auto DirectedGraph<T>::rbegin() noexcept -> reverse_iterator { return reverse_iterator(end()); }
template <typename T>
auto DirectedGraph<T>::rend() noexcept -> reverse_iterator { return reverse_iterator(begin()); }
template <typename T>
auto DirectedGraph<T>::rbegin() const noexcept -> const_reverse_iterator { return const_reverse_iterator(end()); }
template <typename T>
auto DirectedGraph<T>::rend() const noexcept -> const_reverse_iterator { return const_reverse_iterator(begin()); }
template <typename T>
auto DirectedGraph<T>::crbegin() const noexcept -> const_reverse_iterator { return const_reverse_iterator(cend()); }
template <typename T>
auto DirectedGraph<T>::crend() const noexcept -> const_reverse_iterator { return const_reverse_iterator(cbegin()); }

template <typename T>
auto DirectedGraph<T>::edgesBegin() noexcept -> edge_iterator {
    Leader* first = findNextWithEdges(verticesHead_);
    return edge_iterator(this, first, first != nullptr ? first->trailHead : nullptr);
}
template <typename T>
auto DirectedGraph<T>::edgesEnd() noexcept -> edge_iterator { return edge_iterator(this, nullptr, nullptr); }
template <typename T>
auto DirectedGraph<T>::edgesBegin() const noexcept -> const_edge_iterator {
    Leader* first = findNextWithEdges(verticesHead_);
    return const_edge_iterator(this, first, first != nullptr ? first->trailHead : nullptr);
}
template <typename T>
auto DirectedGraph<T>::edgesEnd() const noexcept -> const_edge_iterator { return const_edge_iterator(this, nullptr, nullptr); }
template <typename T>
auto DirectedGraph<T>::edgesCBegin() const noexcept -> const_edge_iterator { return edgesBegin(); }
template <typename T>
auto DirectedGraph<T>::edgesCEnd() const noexcept -> const_edge_iterator { return edgesEnd(); }
template <typename T>
auto DirectedGraph<T>::edgesRBegin() noexcept -> reverse_edge_iterator { return reverse_edge_iterator(edgesEnd()); }
template <typename T>
auto DirectedGraph<T>::edgesREnd() noexcept -> reverse_edge_iterator { return reverse_edge_iterator(edgesBegin()); }
template <typename T>
auto DirectedGraph<T>::edgesRBegin() const noexcept -> const_reverse_edge_iterator { return const_reverse_edge_iterator(edgesEnd()); }
template <typename T>
auto DirectedGraph<T>::edgesREnd() const noexcept -> const_reverse_edge_iterator { return const_reverse_edge_iterator(edgesBegin()); }
template <typename T>
auto DirectedGraph<T>::edgesCRBegin() const noexcept -> const_reverse_edge_iterator { return const_reverse_edge_iterator(edgesCEnd()); }
template <typename T>
auto DirectedGraph<T>::edgesCREnd() const noexcept -> const_reverse_edge_iterator { return const_reverse_edge_iterator(edgesCBegin()); }

template <typename T>
auto DirectedGraph<T>::incidentBegin(const T& vertex) -> incident_edge_iterator {
    return makeLocalBegin<false, detail::TraversalMode::IncidentEdges>(vertex);
}
template <typename T>
auto DirectedGraph<T>::incidentEnd(const T& vertex) -> incident_edge_iterator {
    return incident_edge_iterator(this, requireLeader(vertex), nullptr, true);
}
template <typename T>
auto DirectedGraph<T>::incidentBegin(const T& vertex) const -> const_incident_edge_iterator {
    return makeLocalBegin<true, detail::TraversalMode::IncidentEdges>(vertex);
}
template <typename T>
auto DirectedGraph<T>::incidentEnd(const T& vertex) const -> const_incident_edge_iterator {
    return const_incident_edge_iterator(this, requireLeader(vertex), nullptr, true);
}
template <typename T>
auto DirectedGraph<T>::incidentCBegin(const T& vertex) const -> const_incident_edge_iterator { return incidentBegin(vertex); }
template <typename T>
auto DirectedGraph<T>::incidentCEnd(const T& vertex) const -> const_incident_edge_iterator { return incidentEnd(vertex); }
template <typename T>
auto DirectedGraph<T>::incidentRBegin(const T& vertex) -> reverse_incident_edge_iterator { return reverse_incident_edge_iterator(incidentEnd(vertex)); }
template <typename T>
auto DirectedGraph<T>::incidentREnd(const T& vertex) -> reverse_incident_edge_iterator { return reverse_incident_edge_iterator(incidentBegin(vertex)); }
template <typename T>
auto DirectedGraph<T>::incidentRBegin(const T& vertex) const -> const_reverse_incident_edge_iterator { return const_reverse_incident_edge_iterator(incidentEnd(vertex)); }
template <typename T>
auto DirectedGraph<T>::incidentREnd(const T& vertex) const -> const_reverse_incident_edge_iterator { return const_reverse_incident_edge_iterator(incidentBegin(vertex)); }
template <typename T>
auto DirectedGraph<T>::incidentCRBegin(const T& vertex) const -> const_reverse_incident_edge_iterator { return const_reverse_incident_edge_iterator(incidentCEnd(vertex)); }
template <typename T>
auto DirectedGraph<T>::incidentCREnd(const T& vertex) const -> const_reverse_incident_edge_iterator { return const_reverse_incident_edge_iterator(incidentCBegin(vertex)); }

template <typename T>
auto DirectedGraph<T>::adjacentBegin(const T& vertex) -> adjacent_vertex_iterator {
    return makeLocalBegin<false, detail::TraversalMode::AdjacentVertices>(vertex);
}
template <typename T>
auto DirectedGraph<T>::adjacentEnd(const T& vertex) -> adjacent_vertex_iterator {
    return adjacent_vertex_iterator(this, requireLeader(vertex), nullptr, true);
}
template <typename T>
auto DirectedGraph<T>::adjacentBegin(const T& vertex) const -> const_adjacent_vertex_iterator {
    return makeLocalBegin<true, detail::TraversalMode::AdjacentVertices>(vertex);
}
template <typename T>
auto DirectedGraph<T>::adjacentEnd(const T& vertex) const -> const_adjacent_vertex_iterator {
    return const_adjacent_vertex_iterator(this, requireLeader(vertex), nullptr, true);
}
template <typename T>
auto DirectedGraph<T>::adjacentCBegin(const T& vertex) const -> const_adjacent_vertex_iterator { return adjacentBegin(vertex); }
template <typename T>
auto DirectedGraph<T>::adjacentCEnd(const T& vertex) const -> const_adjacent_vertex_iterator { return adjacentEnd(vertex); }
template <typename T>
auto DirectedGraph<T>::adjacentRBegin(const T& vertex) -> reverse_adjacent_vertex_iterator { return reverse_adjacent_vertex_iterator(adjacentEnd(vertex)); }
template <typename T>
auto DirectedGraph<T>::adjacentREnd(const T& vertex) -> reverse_adjacent_vertex_iterator { return reverse_adjacent_vertex_iterator(adjacentBegin(vertex)); }
template <typename T>
auto DirectedGraph<T>::adjacentRBegin(const T& vertex) const -> const_reverse_adjacent_vertex_iterator { return const_reverse_adjacent_vertex_iterator(adjacentEnd(vertex)); }
template <typename T>
auto DirectedGraph<T>::adjacentREnd(const T& vertex) const -> const_reverse_adjacent_vertex_iterator { return const_reverse_adjacent_vertex_iterator(adjacentBegin(vertex)); }
template <typename T>
auto DirectedGraph<T>::adjacentCRBegin(const T& vertex) const -> const_reverse_adjacent_vertex_iterator { return const_reverse_adjacent_vertex_iterator(adjacentCEnd(vertex)); }
template <typename T>
auto DirectedGraph<T>::adjacentCREnd(const T& vertex) const -> const_reverse_adjacent_vertex_iterator { return const_reverse_adjacent_vertex_iterator(adjacentCBegin(vertex)); }

// --- Comparisons and stream output ---

template <typename T>
bool DirectedGraph<T>::operator==(const DirectedGraph& other) const {
    return vertexCount_ == other.vertexCount_ &&
           edgeCount_ == other.edgeCount_ &&
           sortedVertices() == other.sortedVertices() &&
           sortedEdges() == other.sortedEdges();
}

template <typename T>
bool DirectedGraph<T>::operator!=(const DirectedGraph& other) const { return !(*this == other); }

template <typename T>
bool DirectedGraph<T>::operator<(const DirectedGraph& other) const {
    const std::vector<T> leftVertices = sortedVertices();
    const std::vector<T> rightVertices = other.sortedVertices();
    if (leftVertices != rightVertices) {
        return leftVertices < rightVertices;
    }
    return sortedEdges() < other.sortedEdges();
}

template <typename T>
bool DirectedGraph<T>::operator<=(const DirectedGraph& other) const { return !(other < *this); }

template <typename T>
bool DirectedGraph<T>::operator>(const DirectedGraph& other) const { return other < *this; }

template <typename T>
bool DirectedGraph<T>::operator>=(const DirectedGraph& other) const { return !(*this < other); }

template <typename T>
std::ostream& operator<<(std::ostream& out, const DirectedGraph<T>& graph) {
    out << "DirectedGraph (vertices: " << graph.vertexCount()
        << ", edges: " << graph.edgeCount() << ")\n  Vertices: [";
    bool firstVertex = true;
    std::for_each(graph.cbegin(), graph.cend(), [&out, &firstVertex](const T& value) {
        if (!firstVertex) {
            out << ", ";
        }
        firstVertex = false;
        out << value;
    });
    out << "]\n  Edges: [";
    bool firstEdge = true;
    std::for_each(
        graph.edgesCBegin(),
        graph.edgesCEnd(),
        [&out, &firstEdge](const typename DirectedGraph<T>::edge_type& edge) {
            if (!firstEdge) {
                out << ", ";
            }
            firstEdge = false;
            out << edge.first << " -> " << edge.second;
        });
    out << "]";
    return out;
}

}  // namespace lab4::graph
