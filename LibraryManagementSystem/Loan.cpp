#include "Loan.h"
#include <iostream>

Loan::Loan(const std::string& loanId, const std::string& memberId, const std::string& bookIsbn, const std::string& issueDate)
    : loanId(loanId), memberId(memberId), bookIsbn(bookIsbn), issueDate(issueDate), returned(false) {
}

std::string Loan::getId() const { return loanId; }
std::string Loan::getMemberId() const { return memberId; }
std::string Loan::getBookIsbn() const { return bookIsbn; }
bool Loan::isReturned() const { return returned; }

void Loan::markReturned() { returned = true; }

double Loan::calculateFine(int overdueDays) const {
    if (overdueDays <= 0) return 0.0;
    return overdueDays * 50.0;
}

void Loan::displayLoan() const {
    std::cout << "Loan ID: " << loanId << " | Member: " << memberId
        << " | ISBN: " << bookIsbn << " | Date: " << issueDate
        << " | Status: " << (returned ? "Returned" : "Active") << "\n";
}