#include "Person.h"

Person::Person() : id("0000"), name("Unknown"), email("none@au.edu.pk") {}

Person::Person(const std::string& id, const std::string& name, const std::string& email)
    : id(id), name(name), email(email) {
}

Person::Person(const Person& other)
    : id(other.id), name(other.name), email(other.email) {
}

Person::~Person() {}

std::string Person::getId() const { return id; }
std::string Person::getName() const { return name; }
std::string Person::getEmail() const { return email; }
void Person::setEmail(const std::string& newEmail) { email = newEmail; }