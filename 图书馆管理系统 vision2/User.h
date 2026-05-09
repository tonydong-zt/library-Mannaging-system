#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
protected:
    string id;
    string name;
    int borrowedCount;

public:
    User();
    User(string id, string name, int borrowedCount);

    string getId() const;
    string getName() const;
    int getBorrowedCount() const;

    void setBorrowedCount(int count);

    bool canBorrow() const;
    void borrowOne();
    void returnOne();

    virtual int getMaxBorrowLimit() const = 0;
    virtual int getBorrowDays() const = 0;   // 新增：借阅天数
    virtual string getType() const = 0;
    virtual void display() const;
    virtual string toFileString() const = 0;

    virtual ~User();
};

class StudentUser : public User {
public:
    StudentUser();
    StudentUser(string id, string name, int borrowedCount);

    int getMaxBorrowLimit() const override;
    int getBorrowDays() const override;
    string getType() const override;
    void display() const override;
    string toFileString() const override;
};

class TeacherUser : public User {
public:
    TeacherUser();
    TeacherUser(string id, string name, int borrowedCount);

    int getMaxBorrowLimit() const override;
    int getBorrowDays() const override;
    string getType() const override;
    void display() const override;
    string toFileString() const override;
};

#endif