#ifndef LIBRARY_H
#define LIBRARY_H

#include "Catalog.h"
#include "Member.h"
#include "Librarian.h"
#include "Loan.h"
#include <vector>
#include <string>

class Library {
private:
    std::string libraryName;
    Catalog catalog;
    std::vector<Member*> members;
    std::vector<Librarian*> librarians;
    std::vector<Loan*> loans;
    int loanCounter;

public:
    Library(const std::string& name);
    ~Library();

    void addBookToCatalog(Book* book);
    void registerMember(Member* member);
    void registerLibrarian(Librarian* librarian);

    void issueBook(const std::string& memberId, const std::string& isbn, const std::string& date);
    void returnBook(const std::string& memberId, const std::string& isbn, int overdueDays);

    void displayCatalog() const;
    void displayUsers() const;
    void displayLoans() const;
};

#endif