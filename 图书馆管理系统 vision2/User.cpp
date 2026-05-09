#include "User.h"
#include <iostream>
#include <sstream>

User::User() : id(""), name(""), borrowedCount(0) {}

User::User(string id, string name, int borrowedCount)
    : id(id), name(name), borrowedCount(borrowedCount) {
}

string User::getId() const { return id; }
string User::getName() const { return name; }
int User::getBorrowedCount() const { return borrowedCount; }

void User::setBorrowedCount(int count) {
    borrowedCount = count;
}

bool User::canBorrow() const {
    return borrowedCount < getMaxBorrowLimit();
}

void User::borrowOne() {
    borrowedCount++;
}

void User::returnOne() {
    if (borrowedCount > 0) borrowedCount--;
}

void User::display() const {
    cout << "用户编号: " << id
        << " | 姓名: " << name
        << " | 已借数量: " << borrowedCount
        << " | 最大可借: " << getMaxBorrowLimit()
        << " | 借期: " << getBorrowDays() << "天"
        << endl;
}

User::~User() {}

StudentUser::StudentUser() : User() {}
StudentUser::StudentUser(string id, string name, int borrowedCount)
    : User(id, name, borrowedCount) {
}

int StudentUser::getMaxBorrowLimit() const { return 5; }
int StudentUser::getBorrowDays() const { return 30; }
string StudentUser::getType() const { return "Student"; }

void StudentUser::display() const {
    cout << "[学生用户] ";
    User::display();
}

string StudentUser::toFileString() const {
    ostringstream oss;
    oss << "Student|" << id << "|" << name << "|" << borrowedCount;
    return oss.str();
}

TeacherUser::TeacherUser() : User() {}
TeacherUser::TeacherUser(string id, string name, int borrowedCount)
    : User(id, name, borrowedCount) {
}

int TeacherUser::getMaxBorrowLimit() const { return 10; }
int TeacherUser::getBorrowDays() const { return 60; }
string TeacherUser::getType() const { return "Teacher"; }

void TeacherUser::display() const {
    cout << "[教师用户] ";
    User::display();
}

string TeacherUser::toFileString() const {
    ostringstream oss;
    oss << "Teacher|" << id << "|" << name << "|" << borrowedCount;
    return oss.str();
}