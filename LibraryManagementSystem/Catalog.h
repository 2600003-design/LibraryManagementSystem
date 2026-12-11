#ifndef CATALOG_H
#define CATALOG_H

#include "Book.h"
#include <map>
#include <string>

class Catalog {
private:
    std::map<std::string, Book*> books;

public:
    Catalog();
    ~Catalog();

    void addBook(Book* book);
    void removeBook(const std::string& isbn);
    Book* findBook(const std::string& isbn) const;
    void displayAllBooks() const;
};

#endif