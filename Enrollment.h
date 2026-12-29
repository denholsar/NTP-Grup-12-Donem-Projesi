//152120251033 Hasancan Kasli   28.12.2026

#ifndef ENROLLMENT_H
#define ENROLLMENT_H
#include <string>
#include <vector>
using namespace std;
class Student;
class Assessment;//forward declaration

class Enrollment{
    private:
    Student* student;
    vector<double> scores;
    double average;
    string letterGrade;
    public:
    Enrollment(Student* s): student(s),scores(),average(0.0),letterGrade(""){}
    ~Enrollment(){}
    void setScore(int index,double score);
    double calculateAverage(const vector<Assessment*>& assessments);
    void setLetterGrade(const string& g);
    bool isPassed(const std::vector<Assessment*>& assessments) const;
    Student* getStudent() const;
    const vector<double>& getScores() const;
    double getAverage() const;
    const string& getLetterGrade() const;
    double getScore(int index) const;
};
#endif