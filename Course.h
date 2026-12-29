// Sorumlu: Yasin Koçak (Y)
// Tarih: 29.12.2026

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>

#include "CourseStatus.h"
#include "Enrollment.h"

class Assessment;
class GradingPolicy;
class Instructor;
class Student;

// Bir dersin kayıt, değerlendirme, politika ve durum yönetimi.
// Kural ihlalinde exception fırlatılır, veri değişmez.
class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;   // Course silmez
    std::vector<Assessment*> assessments;
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;   // Course silmez

    void requireOpen(const std::string& operation) const;

    int findEnrollmentIndex(int studentID) const;

public:
    Course(int courseID, const std::string& name, int credits, int capacity,
           Instructor* instructor, GradingPolicy* policy);

    // Sadece Assessment nesnelerini siler.
    ~Course();

    // Çift silmeyi önlemek için kopyalama kapalı.
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    // Başarılı olursa a'yi Course siler, hata olursa çağıran siler.
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);

    // Durum geçişleri ve not işlemleri
    void startGrading();
    void enterScore(int studentID, int index, double score);   // index 0'dan başlar
    void finalizeGrades();

    void printGradeList() const;
    void printProperties() const;
    void printStudentGrade(int studentID) const;

    int getID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    double getTotalWeight() const;
    bool isStudentEnrolled(int studentID) const;
};

#endif
