#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <stdexcept>

#include "model/book.hpp"

using lab4::sorting::Book;

TEST_CASE("Book construction, validation, comparisons, and stream output", "[model][book]") {
    const Book defaultBook;
    REQUIRE(defaultBook.catalogId() == 0);
    REQUIRE(defaultBook.title() == "Untitled");
    REQUIRE(defaultBook.rating() == 0.0);

    REQUIRE_THROWS_AS(Book(1, "", 4.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Book(1, "Negative", -0.1), std::invalid_argument);
    REQUIRE_THROWS_AS(Book(1, "TooHigh", 5.1), std::invalid_argument);

    const Book alpha(1, "Algorithms", 4.9);
    const Book alphaCopy(1, "Algorithms", 4.9);
    const Book beta(2, "Basics", 4.2);
    const Book alphaSameRatingDifferentTitle(3, "Compilers", 4.9);
    const Book alphaSameTitleHigherId(4, "Algorithms", 4.9);

    REQUIRE(alpha == alphaCopy);
    REQUIRE(alpha != beta);
    REQUIRE(beta < alpha);
    REQUIRE(beta <= alpha);
    REQUIRE(alpha > beta);
    REQUIRE(alpha >= beta);
    REQUIRE(alpha < alphaSameRatingDifferentTitle);
    REQUIRE(alpha < alphaSameTitleHigherId);

    std::ostringstream output;
    output << alpha;
    REQUIRE(output.str() == "Book{id=1, title=\"Algorithms\", rating=4.90}");
}
