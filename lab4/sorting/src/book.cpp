#include "model/book.hpp"

#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <utility>

namespace lab4::sorting {

namespace {

constexpr double kMinRating = 0.0;
constexpr double kMaxRating = 5.0;
constexpr double kRatingEpsilon = 1e-9;

}  // namespace

Book::Book() : catalogId_(0), title_("Untitled"), rating_(0.0) {}

Book::Book(int catalogId, std::string title, double rating)
    : catalogId_(catalogId), title_(std::move(title)), rating_(rating) {
    if (title_.empty()) {
        throw std::invalid_argument("Book title must not be empty");
    }
    if (rating_ < kMinRating || rating_ > kMaxRating) {
        throw std::invalid_argument("Book rating must be within [0, 5]");
    }
}

int Book::catalogId() const noexcept {
    return catalogId_;
}

const std::string& Book::title() const noexcept {
    return title_;
}

double Book::rating() const noexcept {
    return rating_;
}

bool Book::operator==(const Book& other) const noexcept {
    return catalogId_ == other.catalogId_ &&
           title_ == other.title_ &&
           std::fabs(rating_ - other.rating_) <= kRatingEpsilon;
}

bool Book::operator!=(const Book& other) const noexcept {
    return !(*this == other);
}

bool Book::operator<(const Book& other) const noexcept {
    if (std::fabs(rating_ - other.rating_) > kRatingEpsilon) {
        return rating_ < other.rating_;
    }
    if (title_ != other.title_) {
        return title_ < other.title_;
    }
    return catalogId_ < other.catalogId_;
}

bool Book::operator<=(const Book& other) const noexcept {
    return !(other < *this);
}

bool Book::operator>(const Book& other) const noexcept {
    return other < *this;
}

bool Book::operator>=(const Book& other) const noexcept {
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& out, const Book& book) {
    out << "Book{id=" << book.catalogId_
        << ", title=\"" << book.title_
        << "\", rating=" << std::fixed << std::setprecision(2) << book.rating_ << "}";
    return out;
}

}  // namespace lab4::sorting
