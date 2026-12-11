#include "Member.h"
#include "LibraryException.h"
#include <algorithm>
#include <iostream>

Member::Member() : Person(), maxBooks(3), fineBalance(0.0) {}

Member::Member(const std::string& id, const std::string& name, const std::string& email, int maxBooks)
    : Person(id, name, email), maxBooks(maxBooks), fineBalance(0.0) {
}

Member::Member(const Member& other)
    : Person(other), maxBooks(other.maxBooks), borrowedISBNs(other.borrowedISBNs), fineBalance(other.fineBalance) {
}

Member::~Member() {}

int Member::getMaxBooks() const { return maxBooks; }
double Member::getFineBalance() const { return fineBalance; }
int Member::getBorrowedCount() const { return static_cast<int>(borrowedISBNs.size()); }
bool Member::canBorrowMore() const { return getBorrowedCount() < maxBooks; }

void Member::addBorrowedBook(const std::string& isbn) {
    if (!canBorrowMore()) {
        throw LibraryException("Borrowing quota exceeded for member: " + name);
    }
    borrowedISBNs.push_back(isbn);
}

void Member::removeBorrowedBook(const std::string& isbn) {
    auto it = std::find(borrowedISBNs.begin(), borrowedISBNs.end(), isbn);
    if (it == borrowedISBNs.end()) {
        throw LibraryException("Member did not borrow book with ISBN: " + isbn);
    }
    borrowedISBNs.erase(it);
}

void Member::addFine(double amount) { fineBalance += amount; }

void Member::payFine(double amount) {
    if (amount > fineBalance) fineBalance = 0.0;
    else fineBalance -= amount;
}

void Member::displayRole() const {
    std::cout << "[Member] ID: " << id << " | Name: " << name
        << " | Borrowed: " << borrowedISBNs.size() << "/" << maxBooks
        << " | Fine: Rs. " << fineBalance << "\n";
}