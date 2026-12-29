// Dosya: Department.h
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Aciklama: Kullanici ve dersleri yoneten, giris ve kayit kurallarini denetleyen Department sinifi.

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include "User.h"
#include "Student.h"
#include "Course.h"
#include "Exceptions.h"
#include <string>
#include <vector>

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    explicit Department(const std::string& name);
    ~Department();

    // Pointer sahipliği (composition) nedeniyle kopyalamayı engelle
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    // Template yardımcı fonksiyon: getID() metoduna sahip herhangi bir sınıf vektöründe arama yapar
    template <typename T>
    static T* findByID(const std::vector<T*>& items, int id) {
        for (T* item : items) {
            if (item != nullptr && item->getID() == id) {
                return item;
            }
        }
        return nullptr;
    }

    // Get ve yönetim metodları
    std::string getName() const;
    void addUser(User* user);
    void addCourse(Course* course);
    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;

    // UML'de tanımlı temel metodlar
    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    // Öğrenci menüsü için yardımcı işlemler
    void drop(int studentID, int courseID);
    void listCourses() const;
    void printStudentCoursesAndGrades(int studentID) const;
};

#endif 