#ifndef PATRON_H
#define PATRON_H

#include "Book.h"
#include <vector>
#include <string>
using namespace std;

class Patron {
    string name;
    int id;
    vector<Book*> borrowedBooks;

public:
    Patron(string n, int i);

    void borrowBook(Book* b);
    void returnBook(Book* b);
    void displayPatron() const;

    int getId() const;
    string getName() const;
    const vector<Book*>& getBorrowedBooks() const;

    bool operator==(const Patron& other) const;
    friend ostream& operator<<(ostream& os, const Patron& p);
};

#endif
