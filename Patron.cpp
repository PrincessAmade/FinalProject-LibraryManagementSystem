#include "Patron.h"
#include <algorithm>
#include <iostream>
using namespace std;

Patron::Patron(string n, int i) : name(n), id(i) {}

void Patron::borrowBook(Book* b) {
    borrowedBooks.push_back(b);
}

void Patron::returnBook(Book* b) {
    auto it = find(borrowedBooks.begin(), borrowedBooks.end(), b);
    if (it != borrowedBooks.end()) borrowedBooks.erase(it);
}

void Patron::displayPatron() const {
    cout << "Patron ID: " << id << " | Name: " << name << endl;
    if (borrowedBooks.empty()) {
        cout << "  No books currently borrowed." << endl;
    } else {
        cout << "  Borrowed books:" << endl;
        for (const auto* b : borrowedBooks)
            cout << "    - " << b->getTitle() << endl;
    }
}

int Patron::getId() const { return id; }
string Patron::getName() const { return name; }
const vector<Book*>& Patron::getBorrowedBooks() const { return borrowedBooks; }

bool Patron::operator==(const Patron& other) const {
    return id == other.id;
}

ostream& operator<<(ostream& os, const Patron& p) {
    os << "Patron[" << p.id << "]: " << p.name;
    return os;
}
