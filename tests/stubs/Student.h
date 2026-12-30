// B test destek dosyasi - Sorumlu: Buğra Yılmaz (B)
// Tarih: 30.12.2026
#ifndef TEST_STUDENT_H
#define TEST_STUDENT_H
#include <string>

// Sadece izole Instructor testinde kullanilir.
class Student {
    int id;
    std::string name;
public:
    Student(int id, const std::string& name) : id(id), name(name) {}
    int getID() const { return id; }
    std::string getName() const { return name; }
};
#endif
