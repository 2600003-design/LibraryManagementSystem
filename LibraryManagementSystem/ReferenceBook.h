#ifndef REFERENCE_BOOK_H
#define REFERENCE_BOOK_H

#include "Book.h"

class ReferenceBook : public Book {
private:
    std::string shelfSection;

public:
    ReferenceBook(const std::string& isbn, const std::string& title, const std::string& author, const std::string& section);
    ~ReferenceBook() override;

    bool canBeBorrowed() const override;
    void printDetails(std::ostream& os) const override;
};

#endif