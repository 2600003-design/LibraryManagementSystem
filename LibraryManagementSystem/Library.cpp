#include "Library.h"
#include "LibraryException.h"
#include "Utils.h"
#include <iostream>

Library::Library(const std::string& name) : libraryName(name), loanCounter(100) {}

Library::~Library() {
    for (Loan* l : loans) delete l;
}

void Library::addBookToCatalog(Book* book) {
    catalog.addBook(book);
}

void Library::registerMember(Member* member) {
    if (findById(members, member->getId()) != nullptr) {
        throw LibraryException("Member ID already exists: " + member->getId());
    }
    members.push_back(member);
}

void Library::registerLibrarian(Librarian* librarian) {
    if (findById(librarians, librarian->getId()) != nullptr) {
        throw LibraryException("Librarian ID already exists: " + librarian->getId());
    }
    librarians.push_back(librarian);
}

void Library::issueBook(const std::string& memberId, const std::string& isbn, const std::string& date) {
    Member* member = findById(members, memberId);
    if (!member) throw LibraryException("Member ID not found: " + memberId);

    Book* book = catalog.findBook(isbn);
    if (!book) throw LibraryException("Book ISBN not found: " + isbn);

    if (!book->canBeBorrowed()) {
        throw LibraryException("Book cannot be borrowed (either Reference-only or already issued).");
    }

    member->addBorrowedBook(isbn);
    book->setAvailability(false);

    std::string loanId = "L-" + std::to_string(++loanCounter);
    loans.push_back(new Loan(loanId, memberId, isbn, date));
    std::cout << "Success! Book issued. Loan ID: " << loanId << "\n";
}

void Library::returnBook(const std::string& memberId, const std::string& isbn, int overdueDays) {
    Member* member = findById(members, memberId);
    if (!member) throw LibraryException("Member ID not found: " + memberId);

    Book* book = catalog.findBook(isbn);
    if (!book) throw LibraryException("Book ISBN not found: " + isbn);

    member->removeBorrowedBook(isbn);
    book->setAvailability(true);

    for (Loan* loan : loans) {
        if (loan->getMemberId() == memberId && loan->getBookIsbn() == isbn && !loan->isReturned()) {
            loan->markReturned();
            double fine = loan->calculateFine(overdueDays);
            if (fine > 0) {
                member->addFine(fine);
                std::cout << "Book returned with overdue fine of Rs. " << fine << "\n";
            }
            else {
                std::cout << "Book returned on time. No fine.\n";
            }
            return;
        }
    }
}

void Library::displayCatalog() const {
    std::cout << "\n--- " << libraryName << " Catalog (Total Books: " << Book::getTotalBooks() << ") ---\n";
    catalog.displayAllBooks();
}

void Library::displayUsers() const {
    std::cout << "\n--- Registered Staff & Members (Librarians: " << Librarian::getTotalLibrarians() << ") ---\n";
    for (const Librarian* lib : librarians) lib->displayRole();
    for (const Member* mem : members) mem->displayRole();
}

void Library::displayLoans() const {
    std::cout << "\n--- Loan History ---\n";
    if (loans.empty()) std::cout << "No loan records found.\n";
    for (const Loan* loan : loans) loan->displayLoan();
}