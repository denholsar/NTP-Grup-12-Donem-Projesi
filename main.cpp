//152120251033 Hasancan Kasli - 29.12.2026
//g++ -std=c++17 -Wall main.cpp User.cpp Student.cpp Instructor.cpp Department.cpp Course.cpp Enrollment.cpp Assessment.cpp Exam.cpp Homework.cpp Project.cpp LetterGrading.cpp PassFailGrading.cpp -o proje
//.\proje.exe

#include <iostream>
#include <string>
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "InputUtils.h"
using namespace std;

//ogretim elemanlari ogrenciler ve dersler
void loadData(Department& dept, GradingPolicy* letter, GradingPolicy* passFail) {
    Instructor* i1 = new Instructor(1, "Mehmet Oz", "moz", "1111", "Dr.");
    Instructor* i2 = new Instructor(2, "Elif Ak", "eak", "2222", "Prof.");
    dept.addUser(i1);
    dept.addUser(i2);

    dept.addUser(new Student(1001, "Ali Kaya", "akaya", "12345", 30));
    dept.addUser(new Student(1002, "Ayse Demir", "ademir", "12345", 30));
    dept.addUser(new Student(1003, "Can Er", "cer", "12345", 30));
    dept.addUser(new Student(1004, "Ece Su", "esu", "12345", 8));
    dept.addUser(new Student(1005, "Efe Tan", "etan", "12345", 30));

    Course* courses[] = {
        new Course(101, "Nesne Tabanli Programlama I", 4, 30, i1, letter),
        new Course(102, "Lineer Cebir", 3, 2, i2, letter),
        new Course(103, "Fizik II", 4, 30, i2, letter),
        new Course(104, "Calculus II", 2, 30, i1, passFail)
    };

    for (int k = 0; k < 3; k++) {
        courses[k]->addAssessment(new Exam("Vize", 30, 0));
        courses[k]->addAssessment(new Homework("Odev", 20, 10));
        courses[k]->addAssessment(new Exam("Final", 50, 40));
    }

    courses[3]->addAssessment(new Exam("Vize", 30, 0));
    courses[3]->addAssessment(new Project("Proje", 20, 10));
    courses[3]->addAssessment(new Exam("Final", 50, 40));

    for (int k = 0; k < 4; k++)
        dept.addCourse(courses[k]);
}

int main() {
    LetterGrading letter;
    PassFailGrading passFail;
    Department dept("Bilgisayar Muhendisligi");

    try {
        loadData(dept, &letter, &passFail);

        while (true) {//arayuz loopu
            cout << "\nAna Menu\n1. Giris yap\n2. Dersleri listele\n3. Cikis\n";
            int secim = readValue<int>("Seciminiz: ");
            if (secim == 3) break;

            try {
                if (secim == 1) {
                    string kullanici = readValue<string>("Kullanici adi: ");
                    string sifre = readValue<string>("Sifre: ");
                    dept.login(kullanici, sifre)->showMenu(dept);
                } else if (secim == 2) {
                    dept.listCourses();
                } else {
                    cout << "Gecersiz secim.\n";
                }
            } catch (const exception& e) {
                cout << "Hata: " << e.what() << '\n';
            }
        }
    } catch (const exception& e) {
        cout << "Hata: " << e.what() << '\n';
    }
    return 0;
}