#include "Book.h"
#include <iostream>
#include <sstream>
#include <iomanip>

Book::Book()
    : id(""), title(""), author(""), totalCount(0), availableCount(0),
    borrowCount(0), ratingSum(0), ratingCount(0) {
}

Book::Book(string id, string title, string author, int totalCount, int availableCount,
    int borrowCount, int ratingSum, int ratingCount)
    : id(id), title(title), author(author), totalCount(totalCount),
    availableCount(availableCount), borrowCount(borrowCount),
    ratingSum(ratingSum), ratingCount(ratingCount) {
}

string Book::getId() const { return id; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
int Book::getTotalCount() const { return totalCount; }
int Book::getAvailableCount() const { return availableCount; }
int Book::getBorrowCount() const { return borrowCount; }
int Book::getRatingSum() const { return ratingSum; }
int Book::getRatingCount() const { return ratingCount; }

double Book::getAverageRating() const {
    if (ratingCount == 0) return 0.0;
    return 1.0 * ratingSum / ratingCount;
}

void Book::setTitle(const string& title) { this->title = title; }
void Book::setAuthor(const string& author) { this->author = author; }
void Book::setTotalCount(int totalCount) { this->totalCount = totalCount; }
void Book::setAvailableCount(int availableCount) { this->availableCount = availableCount; }

bool Book::borrowBook() {
    if (availableCount <= 0) return false;
    availableCount--;
    return true;
}

bool Book::returnBook() {
    if (availableCount >= totalCount) return false;
    availableCount++;
    return true;
}

void Book::addBorrowCount() {
    borrowCount++;
}

void Book::addRating(int score) {
    ratingSum += score;
    ratingCount++;
}

void Book::display() const {
    cout << "图书编号: " << id
        << " | 书名: " << title
        << " | 作者: " << author
        << " | 总库存: " << totalCount
        << " | 可借数量: " << availableCount
        << " | 借阅次数: " << borrowCount
        << " | 平均评分: " << fixed << setprecision(2) << getAverageRating()
        << endl;
}

string Book::toFileString() const {
    ostringstream oss;
    oss << id << "|" << title << "|" << author << "|"
        << totalCount << "|" << availableCount << "|"
        << borrowCount << "|" << ratingSum << "|" << ratingCount;
    return oss.str();
}