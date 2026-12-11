#ifndef LIBRARIAN_H
#define LIBRARIAN_H

#include "Person.h"
#include "Member.h"

class Librarian : public Person {
private:
    std::string shift;
    static int totalLibrarians;

public:
    Librarian();
    Librarian(const std::string& id, const std::string& name, const std::string& email, const std::string& shift);
    ~Librarian() override;

    static int getTotalLibrarians();
    void waiveFine(Member& member, double amount) const;
    void displayRole() const override;
};

#endif