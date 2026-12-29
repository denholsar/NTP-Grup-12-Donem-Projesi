// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"

#include <iostream>
#include <cmath>
#include <limits>
#include <type_traits>
#include <stdexcept>
#include <vector>

using namespace std;

int passed = 0;
int failed = 0;

void check(bool condition, const char* name) {
    if (condition) {
        cout << "PASS: " << name << "\n";
        passed++;
    }
    else {
        cout << "FAIL: " << name << "\n";
        failed++;
    }
}

bool equalDouble(double a, double b) {
    return fabs(a - b) < 0.000001;
}

bool rejectsScore(const Assessment& assessment, double score) {
    try {
        assessment.validateScore(score);
    }
    catch (const out_of_range&) {
        return true;
    }
    return false;
}

int main() {
    Exam exam("Midterm", 30);
    Exam finalExam("Final", 50, 40);
    Homework homework("Homework", 20, 10);
    Project project("Project", 40, 10);

    // Yondergedeki ornek: 21 + 16 + 30 = 67.
    check(equalDouble(exam.contribution(70), 21), "Exam contribution");
    check(equalDouble(homework.contribution(8), 16), "Homework contribution");
    check(equalDouble(finalExam.contribution(60), 30), "Final contribution");
    check(equalDouble(exam.contribution(70) + homework.contribution(8)
                      + finalExam.contribution(60), 67), "Ornek toplam 67");

    check(finalExam.isPassing(40), "Minimum sinav notu esit");
    check(!finalExam.isPassing(35), "Minimum sinav notu alti");
    check(exam.isPassing(0), "Minimum not sarti yok");
    check(homework.isPassing(0), "Homework varsayilan isPassing");
    check(project.isPassing(0), "Project varsayilan isPassing");
    check(equalDouble(homework.getMaxScore(), 10), "Homework maksimum not");
    check(equalDouble(project.getMaxScore(), 110), "Project bonus limiti");
    check(equalDouble(project.contribution(110), 44), "Project bonus katkisi");

    check(rejectsScore(exam, 101), "Sinav 100 uzeri reddedilir");
    check(rejectsScore(exam, -1), "Negatif not reddedilir");
    check(rejectsScore(homework, 10.1), "Odev puan siniri");
    check(rejectsScore(project, 111), "Bonus siniri asimi");
    check(rejectsScore(exam, numeric_limits<double>::quiet_NaN()), "NaN reddedilir");

    try {
        Exam invalid("Invalid", 0);
        check(false, "Sifir agirlik reddedilir");
    }
    catch (const invalid_argument&) {
        check(true, "Sifir agirlik reddedilir");
    }

    try {
        Exam invalid("Invalid", 101);
        check(false, "100 uzeri agirlik reddedilir");
    }
    catch (const invalid_argument&) {
        check(true, "100 uzeri agirlik reddedilir");
    }

    try {
        Exam invalid("Invalid", 20, 101);
        check(false, "Gecersiz minimum sinav notu");
    }
    catch (const invalid_argument&) {
        check(true, "Gecersiz minimum sinav notu");
    }

    try {
        Homework invalid("Invalid", 20, 0);
        check(false, "Sifir maksimum odev puani");
    }
    catch (const invalid_argument&) {
        check(true, "Sifir maksimum odev puani");
    }

    try {
        Project invalid("Invalid", 20, -1);
        check(false, "Negatif bonus limiti");
    }
    catch (const invalid_argument&) {
        check(true, "Negatif bonus limiti");
    }

    // Alt siniflar ortak Assessment pointer'i uzerinden kullanilir.
    vector<Assessment*> assessments = {&exam, &homework, &project};
    check(assessments[0]->getMaxScore() == 100 &&
          assessments[1]->getMaxScore() == 10 &&
          assessments[2]->getMaxScore() == 110, "Polymorphism");

    check(has_virtual_destructor<Assessment>::value, "Assessment virtual destructor");

    // Ara carpim tasarsa gecerli bir not sonsuza donusmemeli.
    double largest = numeric_limits<double>::max();
    Homework largeHomework("Large", 20, largest);
    Project largeProject("Large", 50, largest);
    check(largeHomework.contribution(largest) == 20, "Buyuk odev puani");
    check(largeProject.contribution(largest) == largest / 2, "Buyuk bonus puani");

    cout << "\nToplam: " << passed << " basarili, " << failed << " basarisiz.\n";
    return failed == 0 ? 0 : 1;
}
