// B test destek dosyasi - Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
// Yalnizca B testleri icin sahte Department. Projeye eklemeyin.
#ifndef TEST_DEPARTMENT_H
#define TEST_DEPARTMENT_H
#include "Course.h"

class Department {
private:
    std::vector<Course*> courses;
public:
    void addCourse(Course* course) { courses.push_back(course); }
    const std::vector<Course*>& getCourses() const { return courses; }
    Course* findCourse(int courseID) {
        for (Course* course : courses) {
            if (course->getID() == courseID) return course;
        }
        return nullptr;
    }
};
#endif
