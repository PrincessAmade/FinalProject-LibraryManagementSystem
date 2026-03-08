#include "Library.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
using namespace std;

Library::~Library() {
    for (auto* b : books) delete b;
}

Book* Library::findBookByTitle(const string& title) {
    for (auto* b : books)
        if (b->getTitle() == title) return b;
    return nullptr;
}

Patron* Library::findPatronById(int id) {
    for (auto& p : patrons)
        if (p.getId() == id) return &p;
    return nullptr;
}

void Library::addBook(Book* b) {
    books.push_back(b);
}

void Library::addPatron(const Patron& p) {
    patrons.push_back(p);
}

void Library::checkoutBook(int patronId, const string& title) {
    Patron* patron = findPatronById(patronId);
    if (!patron) throw LibraryException("Patron ID not found: " + to_string(patronId));

    Book* book = findBookByTitle(title);
    if (!book) throw LibraryException("Book not found: " + title);

    if (book->getStatus() == BookStatus::CheckedOut)
        throw LibraryException("Book is already checked out: " + title);

    book->setStatus(BookStatus::CheckedOut);
    patron->borrowBook(book);
    transactions.emplace_back(patronId, title, "Checkout");
    cout << "Checked out \"" << title << "\" to patron " << patron->getName() << endl;
}

void Library::returnBook(int patronId, const string& title) {
    Patron* patron = findPatronById(patronId);
    if (!patron) throw LibraryException("Patron ID not found: " + to_string(patronId));

    Book* book = findBookByTitle(title);
    if (!book) throw LibraryException("Book not found: " + title);

    if (book->getStatus() == BookStatus::Available)
        throw LibraryException("Book was not checked out: " + title);

    book->setStatus(BookStatus::Available);
    patron->returnBook(book);
    transactions.emplace_back(patronId, title, "Return");
    cout << "Returned \"" << title << "\" from patron " << patron->getName() << endl;
}

void Library::loadData() {
    ifstream bfile("books.txt");
    if (!bfile) throw LibraryException("Failed to open books.txt");
    string line;
    while (getline(bfile, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string genre, title, author, type, extra;
        getline(ss, genre, ',');
        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, type, ',');
        getline(ss, extra);
        Genre g = stringToGenre(genre);
        if (type == "EBook")
            books.push_back(new EBook(title, author, g, stod(extra)));
        else
            books.push_back(new PrintedBook(title, author, g, stoi(extra)));
    }

    ifstream pfile("patrons.txt");
    if (!pfile) throw LibraryException("Failed to open patrons.txt");
    while (getline(pfile, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string idStr, name;
        getline(ss, idStr, ',');
        getline(ss, name);
        patrons.emplace_back(name, stoi(idStr));
    }
}

void Library::saveData() const {
    ofstream bfile("books.txt");
    for (const auto* b : books)
        bfile << genreToString(b->getGenre()) << "," << b->getTitle() << ","
              << b->getAuthor() << "," << b->getType() << "," << b->getExtra() << "\n";

    ofstream pfile("patrons.txt");
    for (const auto& p : patrons)
        pfile << p.getId() << "," << p.getName() << "\n";

    ofstream tfile("transactions.txt", ios::app);
    for (const auto& t : transactions)
        tfile << t.toString() << "\n";
}

void Library::displayBooks() const {
    cout << "\n===== Books in Library =====\n";
    for (const auto* b : books) b->displayInfo();
}

void Library::displayPatrons() const {
    cout << "\n===== Registered Patrons =====\n";
    for (const auto& p : patrons) p.displayPatron();
}

void Library::displayTransactions() const {
    cout << "\n===== Transaction History =====\n";
    for (const auto& t : transactions) t.displayTransaction();
}

void Library::searchByAuthor(const string& author) const {
    cout << "\n===== Search Results for Author: " << author << " =====\n";
    bool found = false;
    for (const auto* b : books) {
        if (b->getAuthor().find(author) != string::npos) {
            b->displayInfo();
            found = true;
        }
    }
    if (!found) cout << "No books found by that author.\n";
}

void Library::searchByGenre(Genre g) const {
    cout << "\n===== Search Results for Genre: " << genreToString(g) << " =====\n";
    bool found = false;
    for (const auto* b : books) {
        if (b->getGenre() == g) {
            b->displayInfo();
            found = true;
        }
    }
    if (!found) cout << "No books found in that genre.\n";
}
