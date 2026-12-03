#pragma once

#include <string>

namespace museum {

class Author {
public:
    Author() = default;
    Author(std::string fullName, int birthYear, int deathYear, std::string nationality, std::string biographySummary);

    const std::string& fullName() const noexcept { return fullName_; }
    int birthYear() const noexcept { return birthYear_; }
    int deathYear() const noexcept { return deathYear_; }
    const std::string& nationality() const noexcept { return nationality_; }
    const std::string& biographySummary() const noexcept { return biographySummary_; }

    int calculateLifespan() const;
    bool isContemporary(int referenceYear) const;
    std::string formatAttribution() const;

private:
    std::string fullName_;
    int birthYear_ = 0;
    int deathYear_ = 0;
    std::string nationality_;
    std::string biographySummary_;
};

} // namespace museum
