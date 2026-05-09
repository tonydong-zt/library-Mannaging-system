#ifndef REVIEW_H
#define REVIEW_H

#include <string>
using namespace std;

class Review {
private:
    string userId;
    string bookId;
    int score;
    string comment;
    string reviewDate;

public:
    Review();
    Review(string userId, string bookId, int score, string comment, string reviewDate);

    string getUserId() const;
    string getBookId() const;
    int getScore() const;
    string getComment() const;
    string getReviewDate() const;

    void display() const;
    string toFileString() const;
};

#endif