#pragma once

#include <ostream>
#include <string>

namespace lab4::sorting {

class Book {
public:
    Book();
    Book(int catalogId, std::string title, double rating);

    int catalogId() const noexcept;
    const std::string& title() const noexcept;
    double rating() const noexcept;

    bool operator==(const Book& other) const noexcept;
    bool operator!=(const Book& other) const noexcept;
    bool operator<(const Book& other) const noexcept;
    bool operator<=(const Book& other) const noexcept;
    bool operator>(const Book& other) const noexcept;
    bool operator>=(const Book& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const Book& book);

private:
    int catalogId_;
    std::string title_;
    double rating_;
};

}  // namespace lab4::sorting
