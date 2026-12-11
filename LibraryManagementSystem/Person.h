#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

class Person {
protected:
    const std::string id;
    std::string name;
    std::string email;

public:
    Person();
    Person(const std::string& id, const std::string& name, const std::string& email);
    Person(const Person& other);
    virtual ~Person();

    std::string getId() const;
    std::string getName() const;
    std::string getEmail() const;
    void setEmail(const std::string& newEmail);

    virtual void displayRole() const = 0;
};

#endif