#include "Book.h"

int Book::totalBooks = 0;

Book::Book() : isbn("000-0"), title("Untitled"), author("Unknown"), isAvailable(true) {
    totalBooks++;
}

Book::Book(const std::string& isbn, const std::string& title, const std::string& author)
    : isbn(isbn), title(title), author(author), isAvailable(true) {
    totalBooks++;
}

Book::Book(const Book& other)
    : isbn(other.isbn), title(other.title), author(other.author), isAvailable(other.isAvailable) {
    totalBooks++;
}

Book::~Book() { totalBooks--; }

std::string Book::getIsbn() const { return isbn; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
bool Book::getAvailability() const { return isAvailable; }
void Book::setAvailability(bool status) { isAvailable = status; }
int Book::getTotalBooks() { return totalBooks; }

bool Book::canBeBorrowed() const { return isAvailable; }

void Book::printDetails(std::ostream& os) const {
    os << "[Circulating] ISBN: " << isbn << " | \"" << title << "\" by " << author
        << " | Status: " << (isAvailable ? "Available" : "Issued");
}

bool Book::operator==(const Book& other) const {
    return this->isbn == other.isbn;
}

std::ostream& operator<<(std::ostream& os, const Book& book) {
    book.printDetails(os);
    return os;
}