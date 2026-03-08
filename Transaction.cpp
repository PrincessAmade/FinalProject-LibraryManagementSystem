#include "Transaction.h"
#include <ctime>
#include <sstream>
using namespace std;

Transaction::Transaction(int pid, string bt, string txType)
    : patronId(pid), bookTitle(bt), type(txType) {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    date = string(buf);
}

void Transaction::displayTransaction() const {
    cout << "[" << date << "] " << type << " | Patron ID: " << patronId
         << " | Book: " << bookTitle << endl;
}

string Transaction::toString() const {
    return date + "," + type + "," + to_string(patronId) + "," + bookTitle;
}
