#ifndef MEMBER_H
#define MEMBER_H

#include "Person.h"
#include <vector>
#include <string>

class Member : public Person {
private:
    int maxBooks;
    std::vector<std::string> borrowedISBNs;
    double fineBalance;

public:
    Member();
    Member(const std::string& id, const std::string& name, const std::string& email, int maxBooks = 3);
    Member(const Member& other);
    ~Member() override;

    int getMaxBooks() const;
    double getFineBalance() const;
    int getBorrowedCount() const;
    bool canBorrowMore() const;

    void addBorrowedBook(const std::string& isbn);
    void removeBorrowedBook(const std::string& isbn);
    void addFine(double amount);
    void payFine(double amount);

    void displayRole() const override;
};

#endif