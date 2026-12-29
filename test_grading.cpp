//152120251033 Hasancan Kasli - 29.12.2026

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Enrollment.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
using namespace std;

int hataSayisi = 0;

void check(const string& baslik, bool kosul) {//test basarili mi degil mi anlamak icin
    cout << (kosul ? "[GECTI] " : "[KALDI] ") << baslik << '\n';
    if (!kosul) hataSayisi++;
}
//testler icin fonksiyonlar
void testLetterGrading() {
    LetterGrading g;
    double sinir[] = {90, 85, 80, 75, 70, 65, 60, 50};
    string harf[] = {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};
    for (int i = 0; i < 8; i++) {
        check(harf[i] + " alt siniri", g.letterFor(sinir[i], true) == harf[i]);
        check(harf[i] + " sinirin alti", g.letterFor(sinir[i] - 0.01, true) == harf[i + 1]);
    }
    check("Sart saglanmadi -> FF", g.letterFor(95, false) == "FF");
}

void testPassFailGrading() {
    PassFailGrading g;
    check("60 -> YT", g.letterFor(60, true) == "YT");
    check("59.99 -> YZ", g.letterFor(59.99, true) == "YZ");
    check("Sart saglanmadi -> YZ", g.letterFor(80, false) == "YZ");
}

void testEnrollment() {
    Exam vize("Vize", 30, 0);
    Homework odev("Odev", 20, 10);
    Exam final_("Final", 50, 40);
    Project proje("Proje", 20, 10);
    vector<Assessment*> normal = {&vize, &odev, &final_};
    vector<Assessment*> projeli = {&vize, &proje, &final_};

    Enrollment e(nullptr);
    check("Girilmemis not 0", e.getScore(0) == 0.0);

    e.setScore(2, 60);
    check("setScore bosluklari 0 yapar", e.getScores().size() == 3 && e.getScore(0) == 0.0);

    e.setScore(0, 70);
    check("Eksik notla ortalama 51.00", e.calculateAverage(normal) == 51.0);

    e.setScore(1, 8);
    check("70, 8, 60 -> 67.00", e.calculateAverage(normal) == 67.0 && e.getAverage() == 67.0);
    check("Minimum sart saglandi", e.isPassed(normal));

    e.setScore(2, 35);
    check("Final 35 -> sart saglanmadi", !e.isPassed(normal));

    e.setScore(1, 110);
    e.setScore(2, 60);
    check("Bonuslu proje -> 73.00", e.calculateAverage(projeli) == 73.0);

    e.setScore(0, 100);
    e.setScore(2, 100);
    check("Ortalama 100 ile sinirli", e.calculateAverage(projeli) == 100.0);

    e.setLetterGrade("AA");
    check("Harf notu kaydedilir", e.getLetterGrade() == "AA");

    bool hataGeldi = false;
    try {
        e.setScore(-1, 50);
    } catch (const out_of_range&) {
        hataGeldi = true;
    }
    check("Negatif sira reddedilir", hataGeldi);
}

int main() {
    testLetterGrading();
    testPassFailGrading();
    testEnrollment();
    cout << "\nKalan test sayisi: " << hataSayisi << '\n';
    return hataSayisi == 0 ? 0 : 1;
}