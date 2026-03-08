#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Patron.h"
#include "Transaction.h"
#include <vector>
#include <stdexcept>
using namespace std;

class LibraryException : public runtime_error {
public:
    explicit LibraryException(const string& msg) : runtime_error(msg) {}
};

class Library {
    vector<Book*> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    Book* findBookByTitle(const string& title);
    Patron* findPatronById(int id);

public:
    ~Library();

    void loadData();
    void saveData() const;

    void addBook(Book* b);
    void addPatron(const Patron& p);

    void checkoutBook(int patronId, const string& title);
    void returnBook(int patronId, const string& title);

    void displayBooks() const;
    void displayPatrons() const;
    void displayTransactions() const;

    void searchByAuthor(const string& author) const;
    void searchByGenre(Genre g) const;
};

#endif
