#include "Catalog.h"
#include "LibraryException.h"
#include <iostream>

Catalog::Catalog() {}

Catalog::~Catalog() {
    for (auto& pair : books) {
        delete pair.second;
    }
    books.clear();
}

void Catalog::addBook(Book* book) {
    if (books.find(book->getIsbn()) != books.end()) {
        std::string dupIsbn = book->getIsbn();
        delete book;
        throw LibraryException("Duplicate ISBN detected: " + dupIsbn);
    }
    books[book->getIsbn()] = book;
}

void Catalog::removeBook(const std::string& isbn) {
    auto it = books.find(isbn);
    if (it == books.end()) {
        throw LibraryException("Cannot remove. Book not found with ISBN: " + isbn);
    }
    delete it->second;
    books.erase(it);
}

Book* Catalog::findBook(const std::string& isbn) const {
    auto it = books.find(isbn);
    if (it == books.end()) {
        return nullptr;
    }
    return it->second;
}

void Catalog::displayAllBooks() const {
    if (books.empty()) {
        std::cout << "Catalog is currently empty.\n";
        return;
    }
    for (const auto& pair : books) {
        std::cout << *(pair.second) << "\n";
    }
}