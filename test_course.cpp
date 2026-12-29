// Sorumlu: Yasin Koçak (Y)
// Tarih: 29.12.2026

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Student.h"

// Course sınıfının testleri
int passedCount = 0;
int failedCount = 0;

void check(const std::string& title, bool condition) {
    std::cout << (condition ? "[GEÇTİ] " : "[KALDI] ") << title << "\n";
    condition ? ++passedCount : ++failedCount;
}

template <typename Operation>
void expectError(const std::string& title, Operation operation) {
    try {
        operation();
        check(title + " (hata bekleniyordu)", false);
    } catch (const std::exception& e) {
        check(title, true);
        std::cout << "        Mesaj: " << e.what() << "\n";
    }
}

void tryAdd(Course& course, Assessment* a) {
    try {
        course.addAssessment(a);
    } catch (...) {
        delete a;
        throw;
    }
}

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul");
#endif

    Instructor teacher(1, "Zeynep Arslan", "zarslan", "123", "Dr.");
    Student ali(1001, "Ali Kaya", "akaya", "12345", 30);
    Student ayse(1002, "Ayşe Demir", "ademir", "12345", 30);
    Student can(1003, "Can Yıldız", "cyildiz", "12345", 30);
    LetterGrading letter;
    PassFailGrading passFail;

    Course course(101, "Nesne Tabanlı Programlama I", 4, 2, &teacher, &letter);

    std::cout << "--- 1. Kayıt kuralları ---\n";
    course.enroll(&ali);
    check("Başarılı kayıt", course.isStudentEnrolled(1001));
    expectError("Tekrar kayıt reddedilir", [&] { course.enroll(&ali); });
    course.enroll(&ayse);
    expectError("Kapasite aşımı reddedilir", [&] { course.enroll(&can); });
    check("Reddedilen kayıtlar veriyi değiştirmedi",
          course.getEnrollments().size() == 2 && !course.isStudentEnrolled(1003));
    course.drop(1002);
    check("Dersi bırakma", !course.isStudentEnrolled(1002));
    expectError("Kayıtlı olmayan öğrenci dersi bırakamaz", [&] { course.drop(1002); });
    course.enroll(&ayse);

    std::cout << "\n--- 2. Ağırlık kuralları ---\n";
    course.addAssessment(new Exam("Vize", 30, 0));
    course.addAssessment(new Homework("Ödev", 20, 10));
    expectError("Toplam ağırlık 100'ü aşamaz", [&] { tryAdd(course, new Exam("Final", 60, 40)); });
    check("Reddedilen değerlendirme eklenmedi",
          course.getAssessments().size() == 2 && course.getTotalWeight() == 50);
    expectError("Ağırlık 100 değilken not girişi başlamaz", [&] { course.startGrading(); });
    check("Ders hâlâ açık", course.getStatus() == CourseStatus::Open);

    std::cout << "\n--- 3. Open durumunda yasak işlemler ---\n";
    expectError("Ders açıkken not girilemez", [&] { course.enterScore(1001, 0, 70); });
    expectError("Open durumundan Finalized durumuna atlanamaz", [&] { course.finalizeGrades(); });

    std::cout << "\n--- 4. Grading durumu ---\n";
    course.addAssessment(new Exam("Final", 50, 40));
    course.startGrading();
    check("Open -> Grading geçişi", course.getStatus() == CourseStatus::Grading);
    expectError("Not girişi ikinci kez başlatılamaz", [&] { course.startGrading(); });
    expectError("Not girişinde kayıt yapılamaz", [&] { course.enroll(&can); });
    expectError("Not girişinde ders bırakılamaz", [&] { course.drop(1001); });
    expectError("Not girişinde değerlendirme eklenemez", [&] { tryAdd(course, new Exam("Ek", 1, 0)); });
    expectError("Not girişinde politika değişmez", [&] { course.setPolicy(&passFail); });

    course.enterScore(1001, 0, 70);
    course.enterScore(1001, 1, 8);
    course.enterScore(1001, 2, 60);
    course.enterScore(1002, 0, 85);
    course.enterScore(1002, 1, 10);
    course.enterScore(1002, 2, 35);
    expectError("Aralık dışı not reddedilir", [&] { course.enterScore(1001, 1, 11); });
    check("Reddedilen not eskisini değiştirmedi", course.getEnrollments()[0].getScore(1) == 8);
    expectError("Geçersiz değerlendirme numarası", [&] { course.enterScore(1001, 3, 50); });
    expectError("Kayıtlı olmayan öğrenciye not girilemez", [&] { course.enterScore(1003, 0, 50); });

    std::cout << "\n--- 5. Finalized durumu ---\n";
    course.finalizeGrades();
    check("Grading -> Finalized geçişi", course.getStatus() == CourseStatus::Finalized);
    const Enrollment& first = course.getEnrollments()[0];
    const Enrollment& second = course.getEnrollments()[1];
    check("Yönerge örneği: 70, 8, 60 -> 67.00 DC",
          first.getAverage() == 67.0 && first.getLetterGrade() == "DC");
    check("Final 35 (alt sınır 40): 63.00 olsa da FF",
          second.getAverage() == 63.0 && second.getLetterGrade() == "FF");
    expectError("Kesinleşen derse not girilemez", [&] { course.enterScore(1001, 0, 100); });
    expectError("Notlar ikinci kez kesinleştirilemez", [&] { course.finalizeGrades(); });
    expectError("Kesinleşen ders geri dönemez", [&] { course.startGrading(); });

    std::cout << "\n--- 6. Politika değişimi (Strategy) ---\n";
    Course seminar(102, "Seminer", 2, 5, &teacher, &letter);
    seminar.setPolicy(&passFail);
    seminar.enroll(&ali);
    seminar.enroll(&can);
    seminar.addAssessment(new Homework("Sunum", 100, 100));
    seminar.startGrading();
    seminar.enterScore(1001, 0, 60);
    seminar.finalizeGrades();
    check("60.00 -> YT", seminar.getEnrollments()[0].getLetterGrade() == "YT");
    check("Girilmemiş not 0 sayılır -> YZ", seminar.getEnrollments()[1].getLetterGrade() == "YZ");

    std::cout << "\n--- 7. Ekran çıktıları ---\n";
    course.printProperties();
    std::cout << "\n";
    course.printGradeList();
    std::cout << "\n";
    course.printStudentGrade(1001);
    expectError("Kayıtlı olmayan öğrencinin notu gösterilmez", [&] { course.printStudentGrade(1003); });
    std::cout << "\n";
    seminar.printGradeList();

    std::cout << "\nSonuç: " << passedCount << " geçti, " << failedCount << " kaldı\n";
    return failedCount == 0 ? 0 : 1;
}
