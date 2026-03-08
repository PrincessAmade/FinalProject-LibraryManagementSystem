#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <iostream>
using namespace std;

class Transaction {
    int patronId;
    string bookTitle;
    string date;
    string type;

public:
    Transaction(int pid, string bt, string txType);
    void displayTransaction() const;
    string toString() const;
};

#endif
