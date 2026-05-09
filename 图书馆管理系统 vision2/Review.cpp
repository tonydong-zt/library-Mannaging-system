#include "Review.h"
#include <iostream>
#include <sstream>

Review::Review() : userId(""), bookId(""), score(0), comment(""), reviewDate("") {}

Review::Review(string userId, string bookId, int score, string comment, string reviewDate)
    : userId(userId), bookId(bookId), score(score), comment(comment), reviewDate(reviewDate) {
}

string Review::getUserId() const { return userId; }
string Review::getBookId() const { return bookId; }
int Review::getScore() const { return score; }
string Review::getComment() const { return comment; }
string Review::getReviewDate() const { return reviewDate; }

void Review::display() const {
    cout << "用户编号: " << userId
        << " | 图书编号: " << bookId
        << " | 评分: " << score
        << " | 评论日期: " << reviewDate
        << " | 评论: " << comment
        << endl;
}

string Review::toFileString() const {
    ostringstream oss;
    oss << userId << "|" << bookId << "|" << score << "|" << comment << "|" << reviewDate;
    return oss.str();
}