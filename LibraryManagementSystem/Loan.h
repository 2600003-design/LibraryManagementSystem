#ifndef LOAN_H
#define LOAN_H

#include <string>

class Loan {
private:
    const std::string loanId;
    std::string memberId;
    std::string bookIsbn;
    std::string issueDate;
    bool returned;

public:
    Loan(const std::string& loanId, const std::string& memberId, const std::string& bookIsbn, const std::string& issueDate);

    std::string getId() const;
    std::string getMemberId() const;
    std::string getBookIsbn() const;
    bool isReturned() const;

    void markReturned();
    double calculateFine(int overdueDays) const;
    void displayLoan() const;
};

#endif