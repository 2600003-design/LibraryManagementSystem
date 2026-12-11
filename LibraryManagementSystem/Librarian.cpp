#include "Librarian.h"
#include <iostream>

int Librarian::totalLibrarians = 0;

Librarian::Librarian() : Person(), shift("Morning") { totalLibrarians++; }

Librarian::Librarian(const std::string& id, const std::string& name, const std::string& email, const std::string& shift)
    : Person(id, name, email), shift(shift) {
    totalLibrarians++;
}

Librarian::~Librarian() { totalLibrarians--; }

int Librarian::getTotalLibrarians() { return totalLibrarians; }

void Librarian::waiveFine(Member& member, double amount) const {
    member.payFine(amount);
    std::cout << "Librarian " << name << " waived Rs. " << amount << " for " << member.getName() << ".\n";
}

void Librarian::displayRole() const {
    std::cout << "[Librarian] ID: " << id << " | Name: " << name << " | Shift: " << shift << "\n";
}