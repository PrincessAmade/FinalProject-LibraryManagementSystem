#include "Book.h"
#include <sstream>
using namespace std;

string genreToString(Genre g) {
    switch(g) {
        case Genre::Fiction:    return "Fiction";
        case Genre::NonFiction: return "NonFiction";
        case Genre::Mystery:    return "Mystery";
        case Genre::Science:    return "Science";
        case Genre::Biography:  return "Biography";
        default: return "Unknown";
    }
}

string statusToString(BookStatus s) {
    return s == BookStatus::Available ? "Available" : "CheckedOut";
}

Genre stringToGenre(const string& s) {
    if (s == "Fiction")    return Genre::Fiction;
    if (s == "NonFiction") return Genre::NonFiction;
    if (s == "Mystery")    return Genre::Mystery;
    if (s == "Science")    return Genre::Science;
    if (s == "Biography")  return Genre::Biography;
    return Genre::Fiction;
}

Book::Book(string t, string a, Genre g)
    : title(t), author(a), genre(g), status(BookStatus::Available) {}

void Book::displayInfo() const {
    cout << "Title: " << title << " | Author: " << author
         << " | Genre: " << genreToString(genre)
         << " | Status: " << statusToString(status) << endl;
}

void Book::setStatus(BookStatus s) { status = s; }
BookStatus Book::getStatus() const { return status; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
Genre Book::getGenre() const { return genre; }

bool Book::operator==(const Book& other) const {
    return title == other.title && author == other.author;
}

ostream& operator<<(ostream& os, const Book& b) {
    os << b.title << " by " << b.author << " [" << genreToString(b.genre) << "] - " << statusToString(b.status);
    return os;
}

EBook::EBook(string t, string a, Genre g, double size)
    : Book(t, a, g), fileSizeMB(size) {}

void EBook::displayInfo() const {
    Book::displayInfo();
    cout << "  [EBook] File Size: " << fileSizeMB << " MB" << endl;
}

string EBook::getExtra() const {
    ostringstream oss;
    oss << fileSizeMB;
    return oss.str();
}

PrintedBook::PrintedBook(string t, string a, Genre g, int pages)
    : Book(t, a, g), pageCount(pages) {}

void PrintedBook::displayInfo() const {
    Book::displayInfo();
    cout << "  [Printed] Pages: " << pageCount << endl;
}

string PrintedBook::getExtra() const {
    return to_string(pageCount);
}
