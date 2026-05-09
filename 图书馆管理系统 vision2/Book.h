#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

class Book {
private:
    string id;
    string title;
    string author;
    int totalCount;
    int availableCount;
    int borrowCount;      // 累计借阅次数
    int ratingSum;        // 评分总和
    int ratingCount;      // 评分人数

public:
    Book();
    Book(string id, string title, string author, int totalCount, int availableCount,
        int borrowCount = 0, int ratingSum = 0, int ratingCount = 0);

    string getId() const;
    string getTitle() const;
    string getAuthor() const;
    int getTotalCount() const;
    int getAvailableCount() const;
    int getBorrowCount() const;
    int getRatingSum() const;
    int getRatingCount() const;
    double getAverageRating() const;

    void setTitle(const string& title);
    void setAuthor(const string& author);
    void setTotalCount(int totalCount);
    void setAvailableCount(int availableCount);

    bool borrowBook();
    bool returnBook();

    void addBorrowCount();
    void addRating(int score);

    void display() const;
    string toFileString() const;
};

#endif