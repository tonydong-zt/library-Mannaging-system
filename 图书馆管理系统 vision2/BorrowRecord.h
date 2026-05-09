#ifndef BORROWRECORD_H
#define BORROWRECORD_H

#include <string>
using namespace std;

class BorrowRecord {
private:
    string userId;
    string bookId;
    string borrowDate;
    string dueDate;     // 应还日期
    string returnDate;  // 实际归还日期
    bool returned;

public:
    BorrowRecord();
    BorrowRecord(string userId, string bookId, string borrowDate,
        string dueDate, string returnDate, bool returned);

    string getUserId() const;
    string getBookId() const;
    string getBorrowDate() const;
    string getDueDate() const;
    string getReturnDate() const;
    bool isReturned() const;

    void setReturned(bool returned);
    void setReturnDate(const string& returnDate);

    void display() const;
    string toFileString() const;
};

#endif