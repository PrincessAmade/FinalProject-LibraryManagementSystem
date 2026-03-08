#include <iostream>
#include <string>
#include <limits>
#include "Library.h"
using namespace std;

void printMenu() {
    cout << "\n========== Library Management System ==========\n";
    cout << "1. Display All Books\n";
    cout << "2. Display All Patrons\n";
    cout << "3. Checkout Book\n";
    cout << "4. Return Book\n";
    cout << "5. Add New Book\n";
    cout << "6. Add New Patron\n";
    cout << "7. Search by Author\n";
    cout << "8. Search by Genre\n";
    cout << "9. Display Transaction History\n";
    cout << "0. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    Library library;

    try {
        library.loadData();
        cout << "Data loaded successfully.\n";
    } catch (const LibraryException& e) {
        cerr << "Warning: " << e.what() << " -- Starting with empty library.\n";
    }

    int choice = -1;
    while (choice != 0) {
        printMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {
            if (choice == 1) {
                library.displayBooks();
            } else if (choice == 2) {
                library.displayPatrons();
            } else if (choice == 3) {
                int id; string title;
                cout << "Enter Patron ID: "; cin >> id;
                cin.ignore();
                cout << "Enter Book Title: "; getline(cin, title);
                library.checkoutBook(id, title);
            } else if (choice == 4) {
                int id; string title;
                cout << "Enter Patron ID: "; cin >> id;
                cin.ignore();
                cout << "Enter Book Title: "; getline(cin, title);
                library.returnBook(id, title);
            } else if (choice == 5) {
                string title, author, genre, type, extra;
                cout << "Title: "; getline(cin, title);
                cout << "Author: "; getline(cin, author);
                cout << "Genre (Fiction/NonFiction/Mystery/Science/Biography): ";
                getline(cin, genre);
                cout << "Type (EBook/Printed): "; getline(cin, type);
                cout << (type == "EBook" ? "File size (MB): " : "Page count: ");
                getline(cin, extra);
                Genre g = stringToGenre(genre);
                if (type == "EBook")
                    library.addBook(new EBook(title, author, g, stod(extra)));
                else
                    library.addBook(new PrintedBook(title, author, g, stoi(extra)));
                cout << "Book added.\n";
            } else if (choice == 6) {
                int id; string name;
                cout << "Patron ID: "; cin >> id;
                cin.ignore();
                cout << "Name: "; getline(cin, name);
                library.addPatron(Patron(name, id));
                cout << "Patron added.\n";
            } else if (choice == 7) {
                string author;
                cout << "Enter author name: "; getline(cin, author);
                library.searchByAuthor(author);
            } else if (choice == 8) {
                string genre;
                cout << "Genre (Fiction/NonFiction/Mystery/Science/Biography): ";
                getline(cin, genre);
                library.searchByGenre(stringToGenre(genre));
            } else if (choice == 9) {
                library.displayTransactions();
            } else if (choice != 0) {
                cout << "Invalid choice.\n";
            }
        } catch (const LibraryException& e) {
            cerr << "Error: " << e.what() << endl;
        } catch (const exception& e) {
            cerr << "Unexpected error: " << e.what() << endl;
        }
    }

    try {
        library.saveData();
        cout << "Data saved. Goodbye!\n";
    } catch (const exception& e) {
        cerr << "Save error: " << e.what() << endl;
    }

    return 0;
}
