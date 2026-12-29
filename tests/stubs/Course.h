// B test destek dosyasi - Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
// Yalnizca B testleri icin sahte Course. Gercek ders kurallarini uygulamaz.
#ifndef TEST_COURSE_H
#define TEST_COURSE_H
#include <vector>
#include <iostream>
#include "Assessment.h"
#include "GradingPolicy.h"

class Instructor;

class Course {
private:
    int id;
    Instructor* instructor;
    std::vector<Assessment*> assessments;
    GradingPolicy* policy = nullptr;
public:
    int added = 0;
    int policies = 0;
    int started = 0;
    int scored = 0;
    int finalized = 0;
    int printed = 0;
    int propertiesPrinted = 0;
    int lastStudent = -1;
    int lastIndex = -1;
    double lastScore = 0;

    Course(int id, Instructor* instructor) : id(id), instructor(instructor) {}
    ~Course() {
        for (Assessment* assessment : assessments) delete assessment;
    }
    int getID() const { return id; }
    Instructor* getInstructor() const { return instructor; }
    const std::vector<Assessment*>& getAssessments() const { return assessments; }
    void printProperties() { propertiesPrinted++; std::cout << "Course " << id << "\n"; }
    void addAssessment(Assessment* assessment) { assessments.push_back(assessment); added++; }
    void setPolicy(GradingPolicy* value) { policy = value; policies++; }
    const GradingPolicy* getPolicy() const { return policy; }
    void startGrading() { started++; }
    void enterScore(int studentID, int index, double score) {
        scored++;
        lastStudent = studentID;
        lastIndex = index;
        lastScore = score;
    }
    void finalizeGrades() { finalized++; }
    void printGradeList() { printed++; }
};
#endif
