// B test destek dosyasi - Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
// Yalnizca B testleri icin sahte User arayuzu. Projeye eklemeyin.
#ifndef TEST_USER_H
#define TEST_USER_H
#include <string>

class Department;

class User {
private:
    int userID;
    std::string name;
public:
    User(int id, const std::string& name, const std::string&, const std::string&)
        : userID(id), name(name) {}
    virtual ~User() {}
    int getID() const { return userID; }
    std::string getName() const { return name; }
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department&) = 0;
    virtual void printProperties() const = 0;
};
#endif
