// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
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

// Konsoldan girilen sayinin tam ve gecerli olmasini kontrol eder.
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
    int courseID = readInt("Ders kimligi: ");
    Course* course = dept.findCourse(courseID);

    if (course == nullptr) {
        throw runtime_error("Ders bulunamadi.");
    }

    if (course->getInstructor() != this) {
        throw runtime_error("Bu ders size ait degil. Islem yapamazsiniz.");
    }

    return course;
}

void Instructor::addAssessmentToCourse(Course* course) {
    cout << "1. Exam\n2. Homework\n3. Project\n";
    int type = readInt("Degerlendirme turu: ");

    if (type < 1 || type > 3) {
        throw invalid_argument("Gecersiz degerlendirme turu.");
    }

    string name = readText("Degerlendirme adi: ");
    double weight = readDouble("Agirlik (%): ");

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
    cout << "1. LetterGrading\n2. PassFailGrading\n";
    int choice = readInt("Notlandirma politikasi: ");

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

    int studentID = readInt("Ogrenci numarasi: ");

    cout << "\nDegerlendirmeler:\n";
    for (size_t i = 0; i < assessments.size(); i++) {
        cout << i + 1 << ". " << assessments[i]->getName()
             << " (Maksimum: " << formatScore(assessments[i]->getMaxScore()) << ")\n";
    }

    int index = readInt("Degerlendirme seciniz: ");
    if (index < 1 || static_cast<size_t>(index) > assessments.size()) {
        throw out_of_range("Gecersiz degerlendirme secimi.");
    }

    double score = readDouble("Not: ");

    // Ekrandaki sira 1'den baslar, vector indexi ise 0'dan baslar.
    assessments[index - 1]->validateScore(score);
    course->enterScore(studentID, index - 1, score);

    cout << "Not kaydedildi: " << formatScore(score) << "\n";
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
