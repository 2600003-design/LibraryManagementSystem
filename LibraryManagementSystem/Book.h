#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book {
protected:
    const std::string isbn;
    std::string title;
    std::string author;
    bool isAvailable;
    static int totalBooks;

public:
    Book();
    Book(const std::string& isbn, const std::string& title, const std::string& author);
    Book(const Book& other);
    virtual ~Book();

    std::string getIsbn() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    bool getAvailability() const;
    void setAvailability(bool status);
    static int getTotalBooks();

    virtual bool canBeBorrowed() const;
    virtual void printDetails(std::ostream& os) const;

    bool operator==(const Book& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Book& book);
};

#endif