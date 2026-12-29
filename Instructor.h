// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"
#include <string>

class Department;
class Course;

class Instructor : public User {
private:
    std::string title;

    Course* selectOwnCourse(Department& dept);
    void listOwnCourses(Department& dept);
    void addAssessmentToCourse(Course* course);
    void changePolicy(Course* course);
    void enterStudentScore(Course* course);

public:
    Instructor(int userID, const std::string& name,
               const std::string& username, const std::string& password,
               const std::string& title);

    std::string getTitle() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
