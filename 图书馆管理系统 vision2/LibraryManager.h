#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include <vector>
#include <string>
#include "Book.h"
#include "User.h"
#include "BorrowRecord.h"
#include "Review.h"
using namespace std;

class LibraryManager {
private:
    vector<Book> books;
    vector<User*> users;
    vector<BorrowRecord> records;
    vector<Review> reviews;

    Book* findBookById(const string& bookId);
    User* findUserById(const string& userId);

    bool hasUnreturnedRecordForBook(const string& bookId) const;
    bool hasUnreturnedRecordForUser(const string& userId) const;
    bool hasBorrowedUnreturned(const string& userId, const string& bookId) const;
    bool hasBorrowedBefore(const string& userId, const string& bookId) const;
    bool hasReviewed(const string& userId, const string& bookId) const;
    bool hasSameTitleAuthor(const string& title, const string& author) const;

    string addDaysToDate(const string& date, int days) const;
    int daysBetween(const string& fromDate, const string& toDate) const;

public:
    LibraryManager();
    ~LibraryManager();

    bool addBook(const Book& book);
    bool removeBook(const string& bookId);
    void showAllBooks() const;
    void findAndShowBook(const string& bookId) const;

    bool addUser(User* user);
    bool removeUser(const string& userId);
    void showAllUsers() const;
    void findAndShowUser(const string& userId) const;

    bool borrowBook(const string& userId, const string& bookId, const string& date);
    bool returnBook(const string& userId, const string& bookId, const string& returnDate);

    void showAllRecords() const;
    void showHotBooksTopN(int n) const;
    void showDueReminders(const string& today) const;

    bool addReview(const string& userId, const string& bookId,
        int score, const string& comment, const string& reviewDate);
    void showBookReviews(const string& bookId) const;

    void saveBooks(const string& filename) const;
    void loadBooks(const string& filename);

    void saveUsers(const string& filename) const;
    void loadUsers(const string& filename);

    void saveRecords(const string& filename) const;
    void loadRecords(const string& filename);

    void saveReviews(const string& filename) const;
    void loadReviews(const string& filename);

    void saveAll() const;
    void loadAll();
};

#endif