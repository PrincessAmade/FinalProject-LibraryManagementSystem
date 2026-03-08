#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>
using namespace std;

enum class Genre { Fiction, NonFiction, Mystery, Science, Biography };
enum class BookStatus { Available, CheckedOut };

string genreToString(Genre g);
string statusToString(BookStatus s);
Genre stringToGenre(const string& s);

class Book {
protected:
    string title;
    string author;
    Genre genre;
    BookStatus status;

public:
    Book(string t, string a, Genre g);
    virtual ~Book() = default;

    virtual void displayInfo() const;
    void setStatus(BookStatus s);
    BookStatus getStatus() const;
    string getTitle() const;
    string getAuthor() const;
    Genre getGenre() const;

    bool operator==(const Book& other) const;
    friend ostream& operator<<(ostream& os, const Book& b);

    virtual string getType() const = 0;
    virtual string getExtra() const = 0;
};

class EBook : public Book {
    double fileSizeMB;
public:
    EBook(string t, string a, Genre g, double size);
    void displayInfo() const override;
    string getType() const override { return "EBook"; }
    string getExtra() const override;
};

class PrintedBook : public Book {
    int pageCount;
public:
    PrintedBook(string t, string a, Genre g, int pages);
    void displayInfo() const override;
    string getType() const override { return "Printed"; }
    string getExtra() const override;
};

#endif
