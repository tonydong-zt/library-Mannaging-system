#include <iostream>
#include <limits>
#include "LibraryManager.h"
using namespace std;

void showMenu() {
    cout << "\n========== 图书管理系统 ==========\n";
    cout << "1. 添加图书\n";
    cout << "2. 删除图书\n";
    cout << "3. 查询图书\n";
    cout << "4. 显示全部图书\n";
    cout << "5. 添加用户\n";
    cout << "6. 删除用户\n";
    cout << "7. 查询用户\n";
    cout << "8. 显示全部用户\n";
    cout << "9. 借书\n";
    cout << "10. 还书\n";
    cout << "11. 显示借阅记录\n";
    cout << "12. 热门图书榜\n";
    cout << "13. 到期提醒\n";
    cout << "14. 添加评论评分\n";
    cout << "15. 查看图书评论\n";
    cout << "16. 保存数据\n";
    cout << "0. 退出系统\n";
    cout << "请选择：";
}

void clearInputLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    LibraryManager manager;
    manager.loadAll();

    int choice;
    do {
        showMenu();
        cin >> choice;
        clearInputLine();

        if (choice == 1) {
            string id, title, author;
            int totalCount;

            cout << "输入图书编号: ";
            getline(cin, id);
            cout << "输入书名: ";
            getline(cin, title);
            cout << "输入作者: ";
            getline(cin, author);
            cout << "输入总库存: ";
            cin >> totalCount;
            clearInputLine();

            if (totalCount <= 0) {
                cout << "总库存必须大于0。" << endl;
                continue;
            }

            if (manager.addBook(Book(id, title, author, totalCount, totalCount))) {
                cout << "添加图书成功！" << endl;
            }
            else {
                cout << "添加失败：图书编号重复，或“书名+作者”重复。" << endl;
            }
        }
        else if (choice == 2) {
            string id;
            cout << "输入要删除的图书编号: ";
            getline(cin, id);

            if (manager.removeBook(id)) {
                cout << "删除图书成功！" << endl;
            }
            else {
                cout << "删除失败：图书不存在，或该图书仍有未归还记录。" << endl;
            }
        }
        else if (choice == 3) {
            string id;
            cout << "输入要查询的图书编号: ";
            getline(cin, id);
            manager.findAndShowBook(id);
        }
        else if (choice == 4) {
            manager.showAllBooks();
        }
        else if (choice == 5) {
            int type;
            string id, name;

            cout << "选择用户类型（1-学生 2-教师）: ";
            cin >> type;
            clearInputLine();

            cout << "输入用户编号: ";
            getline(cin, id);
            cout << "输入姓名: ";
            getline(cin, name);

            User* newUser = nullptr;
            if (type == 1) newUser = new StudentUser(id, name, 0);
            else if (type == 2) newUser = new TeacherUser(id, name, 0);
            else {
                cout << "用户类型输入错误！" << endl;
                continue;
            }

            if (manager.addUser(newUser)) {
                cout << "添加用户成功！" << endl;
            }
            else {
                cout << "添加失败：用户编号已存在。" << endl;
                delete newUser;
            }
        }
        else if (choice == 6) {
            string id;
            cout << "输入要删除的用户编号: ";
            getline(cin, id);

            if (manager.removeUser(id)) {
                cout << "删除用户成功！" << endl;
            }
            else {
                cout << "删除失败：用户不存在，或该用户仍有未归还图书。" << endl;
            }
        }
        else if (choice == 7) {
            string id;
            cout << "输入要查询的用户编号: ";
            getline(cin, id);
            manager.findAndShowUser(id);
        }
        else if (choice == 8) {
            manager.showAllUsers();
        }
        else if (choice == 9) {
            string userId, bookId, date;
            cout << "输入用户编号: ";
            getline(cin, userId);
            cout << "输入图书编号: ";
            getline(cin, bookId);
            cout << "输入借书日期(YYYY-MM-DD): ";
            getline(cin, date);

            manager.borrowBook(userId, bookId, date);
        }
        else if (choice == 10) {
            string userId, bookId, returnDate;
            cout << "输入用户编号: ";
            getline(cin, userId);
            cout << "输入图书编号: ";
            getline(cin, bookId);
            cout << "输入还书日期(YYYY-MM-DD): ";
            getline(cin, returnDate);

            manager.returnBook(userId, bookId, returnDate);
        }
        else if (choice == 11) {
            manager.showAllRecords();
        }
        else if (choice == 12) {
            int n;
            cout << "输入要显示前几名热门图书: ";
            cin >> n;
            clearInputLine();
            manager.showHotBooksTopN(n);
        }
        else if (choice == 13) {
            string today;
            cout << "输入今天日期(YYYY-MM-DD): ";
            getline(cin, today);
            manager.showDueReminders(today);
        }
        else if (choice == 14) {
            string userId, bookId, comment, reviewDate;
            int score;

            cout << "输入用户编号: ";
            getline(cin, userId);
            cout << "输入图书编号: ";
            getline(cin, bookId);
            cout << "输入评分(1~5): ";
            cin >> score;
            clearInputLine();
            cout << "输入评论内容: ";
            getline(cin, comment);
            cout << "输入评论日期(YYYY-MM-DD): ";
            getline(cin, reviewDate);

            manager.addReview(userId, bookId, score, comment, reviewDate);
        }
        else if (choice == 15) {
            string bookId;
            cout << "输入图书编号: ";
            getline(cin, bookId);
            manager.showBookReviews(bookId);
        }
        else if (choice == 16) {
            manager.saveAll();
            cout << "数据保存成功！" << endl;
        }
        else if (choice == 0) {
            manager.saveAll();
            cout << "系统退出，数据已自动保存。" << endl;
        }
        else {
            cout << "无效输入，请重新选择。" << endl;
        }

    } while (choice != 0);

    return 0;
}