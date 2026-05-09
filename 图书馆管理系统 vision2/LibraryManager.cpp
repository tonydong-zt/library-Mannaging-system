#include "LibraryManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <cstdio>

LibraryManager::LibraryManager() {}

LibraryManager::~LibraryManager() {
    for (auto user : users) delete user;
    users.clear();
}

Book* LibraryManager::findBookById(const string& bookId) {
    for (auto& book : books) {
        if (book.getId() == bookId) return &book;
    }
    return nullptr;
}

User* LibraryManager::findUserById(const string& userId) {
    for (auto user : users) {
        if (user->getId() == userId) return user;
    }
    return nullptr;
}

bool LibraryManager::hasUnreturnedRecordForBook(const string& bookId) const {
    for (const auto& record : records) {
        if (record.getBookId() == bookId && !record.isReturned()) return true;
    }
    return false;
}

bool LibraryManager::hasUnreturnedRecordForUser(const string& userId) const {
    for (const auto& record : records) {
        if (record.getUserId() == userId && !record.isReturned()) return true;
    }
    return false;
}

bool LibraryManager::hasBorrowedUnreturned(const string& userId, const string& bookId) const {
    for (const auto& record : records) {
        if (record.getUserId() == userId &&
            record.getBookId() == bookId &&
            !record.isReturned()) {
            return true;
        }
    }
    return false;
}

bool LibraryManager::hasBorrowedBefore(const string& userId, const string& bookId) const {
    for (const auto& record : records) {
        if (record.getUserId() == userId && record.getBookId() == bookId) {
            return true;
        }
    }
    return false;
}

bool LibraryManager::hasReviewed(const string& userId, const string& bookId) const {
    for (const auto& review : reviews) {
        if (review.getUserId() == userId && review.getBookId() == bookId) {
            return true;
        }
    }
    return false;
}

bool LibraryManager::hasSameTitleAuthor(const string& title, const string& author) const {
    for (const auto& book : books) {
        if (book.getTitle() == title && book.getAuthor() == author) {
            return true;
        }
    }
    return false;
}

string LibraryManager::addDaysToDate(const string& date, int days) const {
    int y, m, d;
    if (sscanf_s(date.c_str(), "%d-%d-%d", &y, &m, &d) != 3) {
        return "";
    }

    tm t = {};
    t.tm_year = y - 1900;
    t.tm_mon = m - 1;
    t.tm_mday = d + days;

    mktime(&t);

    char buf[20];
    sprintf_s(buf, sizeof(buf), "%04d-%02d-%02d",
        t.tm_year + 1900, t.tm_mon + 1, t.tm_mday);
    return string(buf);
}

int LibraryManager::daysBetween(const string& fromDate, const string& toDate) const {
    int y1, m1, d1, y2, m2, d2;

    if (sscanf_s(fromDate.c_str(), "%d-%d-%d", &y1, &m1, &d1) != 3) {
        return 0;
    }
    if (sscanf_s(toDate.c_str(), "%d-%d-%d", &y2, &m2, &d2) != 3) {
        return 0;
    }

    tm t1 = {}, t2 = {};
    t1.tm_year = y1 - 1900;
    t1.tm_mon = m1 - 1;
    t1.tm_mday = d1;

    t2.tm_year = y2 - 1900;
    t2.tm_mon = m2 - 1;
    t2.tm_mday = d2;

    time_t time1 = mktime(&t1);
    time_t time2 = mktime(&t2);

    return static_cast<int>((time2 - time1) / (60 * 60 * 24));
}

bool LibraryManager::addBook(const Book& book) {
    if (findBookById(book.getId()) != nullptr) return false;
    if (hasSameTitleAuthor(book.getTitle(), book.getAuthor())) return false;
    books.push_back(book);
    return true;
}

bool LibraryManager::removeBook(const string& bookId) {
    if (hasUnreturnedRecordForBook(bookId)) return false;

    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].getId() == bookId) {
            books.erase(books.begin() + i);
            return true;
        }
    }
    return false;
}

void LibraryManager::showAllBooks() const {
    if (books.empty()) {
        cout << "暂无图书信息。" << endl;
        return;
    }
    for (const auto& book : books) {
        book.display();
    }
}

void LibraryManager::findAndShowBook(const string& bookId) const {
    for (const auto& book : books) {
        if (book.getId() == bookId) {
            book.display();
            return;
        }
    }
    cout << "未找到该图书。" << endl;
}

bool LibraryManager::addUser(User* user) {
    if (findUserById(user->getId()) != nullptr) return false;
    users.push_back(user);
    return true;
}

bool LibraryManager::removeUser(const string& userId) {
    if (hasUnreturnedRecordForUser(userId)) return false;

    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i]->getId() == userId) {
            delete users[i];
            users.erase(users.begin() + i);
            return true;
        }
    }
    return false;
}

void LibraryManager::showAllUsers() const {
    if (users.empty()) {
        cout << "暂无用户信息。" << endl;
        return;
    }
    for (auto user : users) {
        user->display();
    }
}

void LibraryManager::findAndShowUser(const string& userId) const {
    for (auto user : users) {
        if (user->getId() == userId) {
            user->display();
            return;
        }
    }
    cout << "未找到该用户。" << endl;
}

bool LibraryManager::borrowBook(const string& userId, const string& bookId, const string& date) {
    User* user = findUserById(userId);
    Book* book = findBookById(bookId);

    if (!user) {
        cout << "借书失败：用户不存在。" << endl;
        return false;
    }
    if (!book) {
        cout << "借书失败：图书不存在。" << endl;
        return false;
    }
    if (!user->canBorrow()) {
        cout << "借书失败：已达到借书上限。" << endl;
        return false;
    }
    if (hasBorrowedUnreturned(userId, bookId)) {
        cout << "借书失败：该用户已借过这本书且尚未归还。" << endl;
        return false;
    }
    if (!book->borrowBook()) {
        cout << "借书失败：库存不足。" << endl;
        return false;
    }

    string dueDate = addDaysToDate(date, user->getBorrowDays());
    user->borrowOne();
    book->addBorrowCount();
    records.push_back(BorrowRecord(userId, bookId, date, dueDate, "", false));

    cout << "借书成功！应还日期为：" << dueDate << endl;
    return true;
}

bool LibraryManager::returnBook(const string& userId, const string& bookId, const string& returnDate) {
    User* user = findUserById(userId);
    Book* book = findBookById(bookId);

    if (!user) {
        cout << "还书失败：用户不存在。" << endl;
        return false;
    }
    if (!book) {
        cout << "还书失败：图书不存在。" << endl;
        return false;
    }

    for (auto& record : records) {
        if (record.getUserId() == userId &&
            record.getBookId() == bookId &&
            !record.isReturned()) {
            record.setReturned(true);
            record.setReturnDate(returnDate);
            user->returnOne();
            book->returnBook();
            cout << "还书成功！" << endl;
            return true;
        }
    }

    cout << "还书失败：未找到对应未归还记录。" << endl;
    return false;
}

void LibraryManager::showAllRecords() const {
    if (records.empty()) {
        cout << "暂无借阅记录。" << endl;
        return;
    }
    for (const auto& record : records) {
        record.display();
    }
}

void LibraryManager::showHotBooksTopN(int n) const {
    if (books.empty()) {
        cout << "暂无图书信息。" << endl;
        return;
    }

    vector<Book> tmp = books;
    sort(tmp.begin(), tmp.end(), [](const Book& a, const Book& b) {
        if (a.getBorrowCount() != b.getBorrowCount())
            return a.getBorrowCount() > b.getBorrowCount();
        return a.getTitle() < b.getTitle();
        });

    cout << "===== 热门图书榜 Top " << n << " =====" << endl;
    for (int i = 0; i < (int)tmp.size() && i < n; ++i) {
        cout << i + 1 << ". ";
        tmp[i].display();
    }
}

void LibraryManager::showDueReminders(const string& today) const {
    bool found = false;
    cout << "===== 到期提醒（基准日期：" << today << "）=====" << endl;

    for (const auto& record : records) {
        if (record.isReturned()) continue;

        int diff = daysBetween(today, record.getDueDate());
        if (diff < 0) {
            cout << "[已超期 " << -diff << " 天] ";
            record.display();
            found = true;
        }
        else if (diff <= 3) {
            cout << "[即将到期，还剩 " << diff << " 天] ";
            record.display();
            found = true;
        }
    }

    if (!found) {
        cout << "当前没有即将到期或已超期的图书。" << endl;
    }
}

bool LibraryManager::addReview(const string& userId, const string& bookId,
    int score, const string& comment, const string& reviewDate) {
    User* user = findUserById(userId);
    Book* book = findBookById(bookId);

    if (!user) {
        cout << "评论失败：用户不存在。" << endl;
        return false;
    }
    if (!book) {
        cout << "评论失败：图书不存在。" << endl;
        return false;
    }
    if (score < 1 || score > 5) {
        cout << "评论失败：评分必须在1到5之间。" << endl;
        return false;
    }
    if (!hasBorrowedBefore(userId, bookId)) {
        cout << "评论失败：该用户从未借阅过这本书。" << endl;
        return false;
    }
    if (hasReviewed(userId, bookId)) {
        cout << "评论失败：同一用户对同一本书只能评论一次。" << endl;
        return false;
    }

    reviews.push_back(Review(userId, bookId, score, comment, reviewDate));
    book->addRating(score);
    cout << "评论成功！" << endl;
    return true;
}

void LibraryManager::showBookReviews(const string& bookId) const {
    bool found = false;
    cout << "===== 图书评论列表 =====" << endl;
    for (const auto& review : reviews) {
        if (review.getBookId() == bookId) {
            review.display();
            found = true;
        }
    }
    if (!found) {
        cout << "该图书暂无评论。" << endl;
    }
}

void LibraryManager::saveBooks(const string& filename) const {
    ofstream fout(filename);
    if (!fout) return;
    for (const auto& book : books) {
        fout << book.toFileString() << endl;
    }
}

void LibraryManager::loadBooks(const string& filename) {
    ifstream fin(filename);
    if (!fin) return;

    books.clear();
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, title, author, totalStr, availStr, borrowStr, ratingSumStr, ratingCountStr;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, totalStr, '|');
        getline(ss, availStr, '|');
        getline(ss, borrowStr, '|');
        getline(ss, ratingSumStr, '|');
        getline(ss, ratingCountStr, '|');

        books.push_back(Book(
            id, title, author,
            stoi(totalStr), stoi(availStr),
            stoi(borrowStr), stoi(ratingSumStr), stoi(ratingCountStr)
        ));
    }
}

void LibraryManager::saveUsers(const string& filename) const {
    ofstream fout(filename);
    if (!fout) return;
    for (auto user : users) {
        fout << user->toFileString() << endl;
    }
}

void LibraryManager::loadUsers(const string& filename) {
    ifstream fin(filename);
    if (!fin) return;

    for (auto user : users) delete user;
    users.clear();

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string type, id, name, borrowedStr;
        getline(ss, type, '|');
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, borrowedStr, '|');

        if (type == "Student") users.push_back(new StudentUser(id, name, stoi(borrowedStr)));
        else if (type == "Teacher") users.push_back(new TeacherUser(id, name, stoi(borrowedStr)));
    }
}

void LibraryManager::saveRecords(const string& filename) const {
    ofstream fout(filename);
    if (!fout) return;
    for (const auto& record : records) {
        fout << record.toFileString() << endl;
    }
}

void LibraryManager::loadRecords(const string& filename) {
    ifstream fin(filename);
    if (!fin) return;

    records.clear();
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string userId, bookId, borrowDate, dueDate, returnDate, returnedStr;
        getline(ss, userId, '|');
        getline(ss, bookId, '|');
        getline(ss, borrowDate, '|');
        getline(ss, dueDate, '|');
        getline(ss, returnDate, '|');
        getline(ss, returnedStr, '|');

        records.push_back(BorrowRecord(userId, bookId, borrowDate, dueDate, returnDate, returnedStr == "1"));
    }
}

void LibraryManager::saveReviews(const string& filename) const {
    ofstream fout(filename);
    if (!fout) return;
    for (const auto& review : reviews) {
        fout << review.toFileString() << endl;
    }
}

void LibraryManager::loadReviews(const string& filename) {
    ifstream fin(filename);
    if (!fin) return;

    reviews.clear();
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string userId, bookId, scoreStr, comment, reviewDate;
        getline(ss, userId, '|');
        getline(ss, bookId, '|');
        getline(ss, scoreStr, '|');
        getline(ss, comment, '|');
        getline(ss, reviewDate, '|');

        reviews.push_back(Review(userId, bookId, stoi(scoreStr), comment, reviewDate));
    }
}

void LibraryManager::saveAll() const {
    saveBooks("books.txt");
    saveUsers("users.txt");
    saveRecords("records.txt");
    saveReviews("reviews.txt");
}

void LibraryManager::loadAll() {
    loadBooks("books.txt");
    loadUsers("users.txt");
    loadRecords("records.txt");
    loadReviews("reviews.txt");
}