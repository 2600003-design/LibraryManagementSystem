#include <iostream>
#include <limits>
#include "Library.h"
#include "ReferenceBook.h"
#include "LibraryException.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    Library auLibrary("Air University Central Library");

    Member m1("260003", "Shahzaib Qasid", "260003@students.au.edu.pk", 3);
    Member m2("260015", "Ali Raza", "260015@students.au.edu.pk", 2);
    Librarian l1("LIB-01", "Shamsa Kanwal", "shamsa@au.edu.pk", "Morning");

    try {
        auLibrary.registerMember(&m1);
        auLibrary.registerMember(&m2);
        auLibrary.registerLibrarian(&l1);

        auLibrary.addBookToCatalog(new Book("978-0131103627", "The C Programming Language", "Kernighan & Ritchie"));
        auLibrary.addBookToCatalog(new Book("978-0321563842", "The C++ Programming Language", "Bjarne Stroustrup"));
        auLibrary.addBookToCatalog(new ReferenceBook("978-0262033848", "Introduction to Algorithms", "CLRS", "CS-REF-A1"));
    }
    catch (const LibraryException& e) {
        std::cerr << "Initialization Error: " << e.what() << "\n";
    }

    int choice = 0;
    while (true) {
        std::cout << "\n============================================\n"
            << "   AIR UNIVERSITY LIBRARY MANAGEMENT SYSTEM \n"
            << "============================================\n"
            << "1. Add Circulating Book\n"
            << "2. Add Reference Book\n"
            << "3. Display All Books\n"
            << "4. Display Members & Librarians\n"
            << "5. Issue a Book\n"
            << "6. Return a Book\n"
            << "7. View Loan Records\n"
            << "0. Exit\n"
            << "Enter choice: ";

        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        clearInput();

        if (choice == 0) break;

        try {
            if (choice == 1 || choice == 2) {
                std::string isbn, title, author, section;
                std::cout << "Enter ISBN: "; std::getline(std::cin, isbn);
                std::cout << "Enter Title: "; std::getline(std::cin, title);
                std::cout << "Enter Author: "; std::getline(std::cin, author);

                if (choice == 1) {
                    auLibrary.addBookToCatalog(new Book(isbn, title, author));
                }
                else {
                    std::cout << "Enter Shelf Section: "; std::getline(std::cin, section);
                    auLibrary.addBookToCatalog(new ReferenceBook(isbn, title, author, section));
                }
                std::cout << "Book added successfully!\n";
            }
            else if (choice == 3) {
                auLibrary.displayCatalog();
            }
            else if (choice == 4) {
                auLibrary.displayUsers();
            }
            else if (choice == 5) {
                std::string memberId, isbn, date;
                std::cout << "Enter Member ID (e.g., 260003): "; std::getline(std::cin, memberId);
                std::cout << "Enter Book ISBN: "; std::getline(std::cin, isbn);
                std::cout << "Enter Issue Date (DD-MM-YYYY): "; std::getline(std::cin, date);
                auLibrary.issueBook(memberId, isbn, date);
            }
            else if (choice == 6) {
                std::string memberId, isbn;
                int overdueDays;
                std::cout << "Enter Member ID: "; std::getline(std::cin, memberId);
                std::cout << "Enter Book ISBN: "; std::getline(std::cin, isbn);
                std::cout << "Enter Overdue Days (0 if on time): "; std::cin >> overdueDays;
                clearInput();
                auLibrary.returnBook(memberId, isbn, overdueDays);
            }
            else if (choice == 7) {
                auLibrary.displayLoans();
            }
            else {
                std::cout << "Invalid option.\n";
            }
        }
        catch (const LibraryException& ex) {
            std::cerr << "\n[LIBRARY ERROR]: " << ex.what() << "\n";
        }
    }

    std::cout << "Exiting Library System. Goodbye!\n";
    return 0;
}