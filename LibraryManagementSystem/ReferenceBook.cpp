#include "ReferenceBook.h"

ReferenceBook::ReferenceBook(const std::string& isbn, const std::string& title, const std::string& author, const std::string& section)
    : Book(isbn, title, author), shelfSection(section) {
}

ReferenceBook::~ReferenceBook() {}

bool ReferenceBook::canBeBorrowed() const {
    return false;
}

void ReferenceBook::printDetails(std::ostream& os) const {
    os << "[Reference - In-Library Only] ISBN: " << isbn << " | \"" << title << "\" by " << author
        << " | Section: " << shelfSection;
}