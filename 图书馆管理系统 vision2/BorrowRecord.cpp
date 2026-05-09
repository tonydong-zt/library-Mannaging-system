#include "BorrowRecord.h"
#include <iostream>
#include <sstream>

BorrowRecord::BorrowRecord()
    : userId(""), bookId(""), borrowDate(""),
    dueDate(""), returnDate(""), returned(false) {
}

BorrowRecord::BorrowRecord(string userId, string bookId, string borrowDate,
    string dueDate, string returnDate, bool returned)
    : userId(userId), bookId(bookId), borrowDate(borrowDate),
    dueDate(dueDate), returnDate(returnDate), returned(returned) {
}

string BorrowRecord::getUserId() const { return userId; }
string BorrowRecord::getBookId() const { return bookId; }
string BorrowRecord::getBorrowDate() const { return borrowDate; }
string BorrowRecord::getDueDate() const { return dueDate; }
string BorrowRecord::getReturnDate() const { return returnDate; }
bool BorrowRecord::isReturned() const { return returned; }

void BorrowRecord::setReturned(bool returned) {
    this->returned = returned;
}

void BorrowRecord::setReturnDate(const string& returnDate) {
    this->returnDate = returnDate;
}

void BorrowRecord::display() const {
    cout << "用户编号: " << userId
        << " | 图书编号: " << bookId
        << " | 借阅日期: " << borrowDate
        << " | 应还日期: " << dueDate
        << " | 实际归还日期: " << (returnDate.empty() ? "未归还" : returnDate)
        << " | 状态: " << (returned ? "已归还" : "未归还")
        << endl;
}

string BorrowRecord::toFileString() const {
    ostringstream oss;
    oss << userId << "|" << bookId << "|" << borrowDate << "|"
        << dueDate << "|" << returnDate << "|" << returned;
    return oss.str();
}