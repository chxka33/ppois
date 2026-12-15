#include "exhibits/author.hpp"

#include <utility>

namespace museum {

namespace {
constexpr int kContemporaryYearSpan = 100;
} // namespace

Author::Author(std::string fullName, int birthYear, int deathYear, std::string nationality,
               std::string biographySummary)
    : fullName_(std::move(fullName)),
      birthYear_(birthYear),
      deathYear_(deathYear),
      nationality_(std::move(nationality)),
      biographySummary_(std::move(biographySummary)) {}

int Author::calculateLifespan() const {
    if (deathYear_ <= birthYear_) {
        return 0;
    }
    return deathYear_ - birthYear_;
}

bool Author::isContemporary(int referenceYear) const {
    return deathYear_ == 0 || (referenceYear - deathYear_) <= kContemporaryYearSpan;
}

std::string Author::formatAttribution() const {
    if (deathYear_ > 0) {
        return fullName_ + " (" + std::to_string(birthYear_) + "-" + std::to_string(deathYear_) + ", " +
               nationality_ + ")";
    }
    return fullName_ + " (b. " + std::to_string(birthYear_) + ", " + nationality_ + ")";
}

} // namespace museum
