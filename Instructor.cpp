// Sorumlu: Buğra Yılmaz (B)
// Tarih: 30.12.2026
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <memory>
#include <iomanip>
#include <vector>

using namespace std;

namespace {
    // Sadece puani bicimlendir, diger menulerin cout ayarlarini koru.
    string formatScore(double score) {
        ostringstream text;
        text << fixed << setprecision(2) << score;
        return text.str();
    }

    int readInt(const string& message) {
        cout << message;
        string input;
        if (!getline(cin >> ws, input)) {
            throw runtime_error("Girdi sona erdi.");
        }

        istringstream stream(input);
        int number;
        char extra;

        if (!(stream >> number) || (stream >> extra)) {
            throw invalid_argument("Gecerli bir tam sayi giriniz.");
        }

        return number;
    }

    double readDouble(const string& message) {
        cout << message;
        string input;
        if (!getline(cin >> ws, input)) {
            throw runtime_error("Girdi sona erdi.");
        }

        istringstream stream(input);
        double number;
        char extra;

        if (!(stream >> number) || (stream >> extra)) {
            throw invalid_argument("Gecerli bir sayi giriniz.");
        }

        return number;
    }

    string readText(const string& message) {
        cout << message;
        string text;
        if (!getline(cin >> ws, text)) {
            throw runtime_error("Girdi sona erdi.");
        }
        return text;
    }

    // Course kurallari tekrar denetler. Menu gereksiz bilgi istemeden once uyarir.
    void checkStatus(const Course* course, int choice) {
        CourseStatus status = course->getStatus();
        if (choice == 7) return;
        if (status == CourseStatus::Finalized)
            throw runtime_error("Notlar kesinlesti. Listeyi gormek icin 7'yi seciniz.");
        if (choice <= 4 && status == CourseStatus::Grading)
            throw runtime_error("Not girisi zaten basladi. Not girmek icin 5'i seciniz.");
        if (choice >= 5 && status == CourseStatus::Open)
            throw runtime_error("Once 4. Not girisini baslat secenegini kullaniniz.");
    }

    bool confirmFinalization() {
        cout << "Girilmemis notlar 0 kabul edilecek. Bu islem geri alinamaz.\n";
        while (true) {
            string answer = readText("Notlar kesinlestirilsin mi? (E/H, 0 - Geri don): ");
            if (answer == "E" || answer == "e") return true;
            if (answer == "H" || answer == "h" || answer == "0") return false;
            cout << "Lutfen E, H veya 0 giriniz.\n";
        }
    }
}

Instructor::Instructor(int userID, const string& name,
                       const string& username, const string& password,
                       const string& title)
    : User(userID, name, username, password) {
    this->title = title;
}

string Instructor::getTitle() const {
    return title;
}

string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::printProperties() const {
    cout << "ID: " << getID() << endl;
    cout << "Ogretim elemani: " << title << " " << getName() << endl;
    cout << "Rol: " << getRole() << endl;
}

// Ogretim elemani sadece kendisinin verdigi dersleri listeleyebilir.
void Instructor::listOwnCourses(Department& dept) {
    bool found = false;

    cout << "\n--- Derslerim ---\n";
    for (Course* course : dept.getCourses()) {
        if (course != nullptr && course->getInstructor() == this) {
            course->printProperties();
            found = true;
        }
    }

    if (!found) {
        cout << "Size ait ders bulunamadi.\n";
    }
}

// Her ders islemi oncesinde sahiplik kontrolu yapilir.
Course* Instructor::selectOwnCourse(Department& dept) {
    bool found = false;
    cout << "\n--- Dersleriniz ---\n";
    for (Course* item : dept.getCourses()) {
        if (item && item->getInstructor() == this) {
            cout << item->getID() << " - " << item->getName()
                 << " (" << statusToString(item->getStatus()) << ")\n";
            found = true;
        }
    }
    if (!found) {
        cout << "Size ait ders bulunamadi.\n";
        return nullptr;
    }
    int courseID = readInt("Ders kimligi (0 - Geri don): ");
    if (courseID == 0) return nullptr;
    Course* course = dept.findCourse(courseID);

    if (course == nullptr) {
        throw runtime_error("Ders bulunamadi.");
    }

    if (course->getInstructor() != this) {
        throw runtime_error("Bu ders size ait degil. Islem yapamazsiniz.");
    }

    cout << "Secilen ders: " << courseID << " - " << course->getName() << "\n";
    return course;
}

void Instructor::addAssessmentToCourse(Course* course) {
    double total = course->getTotalWeight();
    double remaining = total < 100 ? 100 - total : 0;
    cout << "Mevcut agirlik: %" << formatScore(total)
         << "   Kalan agirlik: %" << formatScore(remaining) << "\n";
    if (remaining == 0) {
        cout << "Toplam agirlik %100. Yeni degerlendirme eklenemez.\n";
        return;
    }
    cout << "1. Sinav (Exam)\n2. Odev (Homework)\n3. Proje (Project)\n0. Geri don\n";
    int type = readInt("Degerlendirme turu: ");
    if (type == 0) return;

    if (type < 1 || type > 3) {
        throw invalid_argument("Gecersiz degerlendirme turu.");
    }

    string name = readText("Degerlendirme adi: ");
    double weight = readDouble("Agirlik (%, 0 - Geri don): ");
    if (weight == 0) return;
    if (weight < 0 || weight > remaining + 1e-6)
        throw invalid_argument("Agirlik pozitif olmali ve kalan agirligi asmamali.");

    // Course eklemeyi kabul etmezse unique_ptr nesneyi otomatik siler.
    unique_ptr<Assessment> assessment;

    if (type == 1) {
        double minScore = readDouble("Minimum sinav notu (yoksa 0): ");
        assessment.reset(new Exam(name, weight, minScore));
    }
    else if (type == 2) {
        double maxScore = readDouble("Maksimum odev puani: ");
        assessment.reset(new Homework(name, weight, maxScore));
    }
    else {
        double bonusLimit = readDouble("Bonus limit (yoksa 0): ");
        assessment.reset(new Project(name, weight, bonusLimit));
    }

    // Basarili eklemeden sonra nesnenin sahipligi Course'a gecer.
    course->addAssessment(assessment.get());
    assessment.release();

    cout << "Degerlendirme eklendi.\n";
}

void Instructor::changePolicy(Course* course) {
    cout << "1. Harf notu (AA-FF, LetterGrading)\n"
         << "2. Yeterli / Yetersiz (YT/YZ, PassFailGrading)\n0. Geri don\n";
    int choice = readInt("Notlandirma politikasi: ");
    if (choice == 0) return;

    // Course politikayi silmez. Durum tutmayan bu iki nesne program
    // boyunca yasadigi icin menu kapandiginda da kullanilabilir.
    static LetterGrading letter;
    static PassFailGrading passFail;

    if (choice == 1) {
        course->setPolicy(&letter);
    }
    else if (choice == 2) {
        course->setPolicy(&passFail);
    }
    else {
        throw invalid_argument("Gecersiz notlandirma politikasi.");
    }

    cout << "Notlandirma politikasi degistirildi.\n";
}

void Instructor::enterStudentScore(Course* course) {
    const vector<Assessment*>& assessments = course->getAssessments();

    if (assessments.empty()) {
        throw runtime_error("Dersin degerlendirmesi bulunamadi.");
    }

    const auto& enrollments = course->getEnrollments();
    if (enrollments.empty()) {
        cout << "Bu derse kayitli ogrenci yok.\n";
        return;
    }
    cout << "\n--- Kayitli ogrenciler ---\n";
    for (const auto& record : enrollments) {
        const Student* student = record.getStudent();
        cout << student->getID() << " - " << student->getName() << "\n";
    }
    int studentID = readInt("Ogrenci numarasi (0 - Geri don): ");
    if (studentID == 0) return;
    const Student* selected = nullptr;
    for (const auto& record : enrollments) {
        if (record.getStudent()->getID() == studentID) {
            selected = record.getStudent();
            break;
        }
    }
    if (!selected) throw invalid_argument("Bu ogrenci derse kayitli degil.");

    cout << "\nDegerlendirmeler:\n";
    for (size_t i = 0; i < assessments.size(); i++) {
        cout << i + 1 << ". " << assessments[i]->getName()
             << " (Maksimum: " << formatScore(assessments[i]->getMaxScore()) << ")\n";
    }

    int index = readInt("Degerlendirme numarasi (0 - Geri don): ");
    if (index == 0) return;
    if (index < 1 || static_cast<size_t>(index) > assessments.size()) {
        throw out_of_range("Gecersiz degerlendirme secimi.");
    }

    // Ekrandaki sira 1'den baslar, vector indexi ise 0'dan baslar.
    const Assessment* assessment = assessments[index - 1];
    string type = "Degerlendirme";
    if (dynamic_cast<const Exam*>(assessment)) type = "Sinav";
    else if (dynamic_cast<const Homework*>(assessment)) type = "Odev";
    else if (dynamic_cast<const Project*>(assessment)) type = "Proje";
    cout << "Ogrenci: " << selected->getName() << " (" << studentID << ")\n"
         << "Degerlendirme: " << assessment->getName() << " (" << type << ")\n"
         << "Gecerli puan araligi: 0.00 - " << formatScore(assessment->getMaxScore()) << "\n";
    // Sifir gecerli bir nottur, bu adimda iptal icin -1 kullanilir.
    double score = readDouble("Not (geri donmek icin -1): ");
    if (score == -1) return;
    assessment->validateScore(score);
    course->enterScore(studentID, index - 1, score);

    cout << selected->getName() << " - " << assessment->getName()
         << " - Not kaydedildi: " << formatScore(score) << "\n";
}

void Instructor::showMenu(Department& dept) {
    while (true) {
        cout << "\n--- Ogretim Elemani Menusu ---\n";
        cout << "1. Derslerimi goster\n";
        cout << "2. Degerlendirme ekle\n";
        cout << "3. Notlandirma politikasini degistir\n";
        cout << "4. Not girisini baslat\n";
        cout << "5. Not gir\n";
        cout << "6. Notlari kesinlestir\n";
        cout << "7. Not listesini goster\n";
        cout << "8. Oturumu kapat\n";

        try {
            int choice = readInt("Seciminiz: ");

            if (choice == 8) {
                cout << "Oturum kapatildi.\n";
                return;
            }

            if (choice == 1) {
                listOwnCourses(dept);
                continue;
            }

            if (choice < 2 || choice > 7) {
                throw invalid_argument("Gecersiz secim.");
            }

            Course* course = selectOwnCourse(dept);
            if (!course) continue;
            checkStatus(course, choice);

            // Asil ders kurallari Course sinifi tarafindan denetlenir.
            switch (choice) {
            case 2:
                addAssessmentToCourse(course);
                break;
            case 3:
                changePolicy(course);
                break;
            case 4:
                course->startGrading();
                cout << "Not girisi baslatildi.\n";
                break;
            case 5:
                enterStudentScore(course);
                break;
            case 6:
                if (!confirmFinalization()) {
                    cout << "Kesinlestirme iptal edildi.\n";
                    break;
                }
                course->finalizeGrades();
                cout << "Notlar kesinlestirildi.\n";
                break;
            case 7:
                course->printGradeList();
                break;
            }
        }
        catch (const exception& e) {
            if (cin.eof() || cin.bad()) {
                return;
            }
            cout << "Hata: " << e.what() << "\n";
        }
    }
}
