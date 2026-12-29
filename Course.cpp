// Sorumlu: Yasin Koçak (Y)
// Tarih: 29.12.2026

#include "Course.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include "Assessment.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "Student.h"

namespace {

const double MAX_WEIGHT = 100.0;
// double toplamlarındaki yuvarlama farkı için
const double EPSILON = 1e-6;

std::string formatNumber(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

// Türkçe harfler UTF-8'de 2 byte; tablo kaymasın diye tek sayılır.
int displayWidth(const std::string& text) {
    int width = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) ++width;
    }
    return width;
}

std::string pad(const std::string& text, int width) {
    int missing = width - displayWidth(text);
    return missing > 0 ? text + std::string(missing, ' ') : text + " ";
}

}

Course::Course(int courseID, const std::string& name, int credits, int capacity,
               Instructor* instructor, GradingPolicy* policy)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor), policy(policy) {
    if (name.empty())
        throw std::invalid_argument("Ders adı boş olamaz.");
    if (credits <= 0)
        throw std::invalid_argument("Ders kredisi pozitif olmalıdır.");
    if (capacity <= 0)
        throw std::invalid_argument("Ders kapasitesi pozitif olmalıdır.");
    if (instructor == nullptr)
        throw std::invalid_argument("Dersin bir öğretim elemanı olmalıdır.");
    if (policy == nullptr)
        throw std::invalid_argument("Dersin bir notlandırma politikası olmalıdır.");
}

Course::~Course() {
    for (Assessment* a : assessments) delete a;
}

void Course::requireOpen(const std::string& operation) const {
    if (status != CourseStatus::Open)
        throw std::logic_error(operation + " yalnızca ders açıkken yapılabilir (şu anki durum: "
                               + statusToString(status) + ").");
}

int Course::findEnrollmentIndex(int studentID) const {
    for (std::size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID)
            return static_cast<int>(i);
    }
    return -1;
}

void Course::addAssessment(Assessment* a) {
    requireOpen("Değerlendirme ekleme");
    if (a == nullptr)
        throw std::invalid_argument("Geçersiz değerlendirme.");

    for (const Assessment* existing : assessments) {
        if (existing == a)
            throw std::invalid_argument("Bu değerlendirme derse zaten eklenmiş.");
    }

    double newTotal = getTotalWeight() + a->getWeight();
    if (newTotal > MAX_WEIGHT + EPSILON)
        throw std::invalid_argument("Toplam ağırlık 100'ü aşamaz (mevcut: "
                                    + formatNumber(getTotalWeight()) + ", eklenmek istenen: "
                                    + formatNumber(a->getWeight()) + ").");

    assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
    requireOpen("Notlandırma politikası değişikliği");
    if (p == nullptr)
        throw std::invalid_argument("Dersin bir notlandırma politikası olmalıdır.");
    policy = p;
}

// Kredi sınırı Department::enroll içinde denetlenir.
void Course::enroll(Student* s) {
    requireOpen("Derse kayıt");
    if (s == nullptr)
        throw std::invalid_argument("Geçersiz öğrenci.");
    if (isStudentEnrolled(s->getID()))
        throw std::logic_error("Öğrenci bu derse zaten kayıtlı.");
    if (static_cast<int>(enrollments.size()) >= capacity)
        throw std::logic_error("Ders kontenjanı dolu (" + std::to_string(capacity) + "/"
                               + std::to_string(capacity) + ").");

    enrollments.push_back(Enrollment(s));
}

void Course::drop(int studentID) {
    requireOpen("Dersi bırakma");
    int position = findEnrollmentIndex(studentID);
    if (position == -1)
        throw std::invalid_argument("Öğrenci bu derse kayıtlı değil.");
    enrollments.erase(enrollments.begin() + position);
}

void Course::startGrading() {
    requireOpen("Not girişini başlatma");
    if (std::fabs(getTotalWeight() - MAX_WEIGHT) > EPSILON)
        throw std::logic_error("Not girişi için toplam ağırlık tam 100 olmalıdır (mevcut: "
                               + formatNumber(getTotalWeight()) + ").");
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    if (status != CourseStatus::Grading)
        throw std::logic_error("Not yalnızca not girişi durumunda girilebilir (şu anki durum: "
                               + statusToString(status) + ").");

    int position = findEnrollmentIndex(studentID);
    if (position == -1)
        throw std::invalid_argument("Öğrenci bu derse kayıtlı değil.");
    if (index < 0 || index >= static_cast<int>(assessments.size()))
        throw std::out_of_range("Geçersiz değerlendirme numarası.");

    assessments[index]->validateScore(score);
    enrollments[position].setScore(index, score);
}

void Course::finalizeGrades() {
    if (status != CourseStatus::Grading)
        throw std::logic_error("Notlar yalnızca not girişi durumunda kesinleştirilebilir (şu anki durum: "
                               + statusToString(status) + ").");

    // Hata olursa asıl kayıtlar bozulmasın diye kopya üzerinde hesaplanır.
    std::vector<Enrollment> results = enrollments;
    for (Enrollment& e : results) {
        double average = e.calculateAverage(assessments);

        bool passed = true;
        for (std::size_t i = 0; i < assessments.size(); ++i) {
            if (!assessments[i]->isPassing(e.getScore(static_cast<int>(i))))
                passed = false;
        }

        // Strategy Pattern
        e.setLetterGrade(policy->letterFor(average, passed));
    }

    enrollments.swap(results);
    status = CourseStatus::Finalized;
}

void Course::printGradeList() const {
    const int ID_WIDTH = 8;
    const int NUMBER_WIDTH = 10;

    int nameWidth = 12;
    for (const Enrollment& e : enrollments) {
        int needed = displayWidth(e.getStudent()->getName()) + 2;
        if (needed > nameWidth) nameWidth = needed;
    }

    std::cout << courseID << " " << name << " (" << statusToString(status) << ")\n";
    if (enrollments.empty()) {
        std::cout << "Bu derse kayıtlı öğrenci yok.\n";
        return;
    }

    std::cout << pad("No", ID_WIDTH) << pad("Ad Soyad", nameWidth);
    for (const Assessment* a : assessments)
        std::cout << pad(a->getName(), std::max(NUMBER_WIDTH, displayWidth(a->getName()) + 2));
    std::cout << pad("Ortalama", NUMBER_WIDTH) << "Harf\n";

    for (const Enrollment& e : enrollments) {
        std::cout << pad(std::to_string(e.getStudent()->getID()), ID_WIDTH)
                  << pad(e.getStudent()->getName(), nameWidth);
        for (std::size_t i = 0; i < assessments.size(); ++i) {
            int width = std::max(NUMBER_WIDTH, displayWidth(assessments[i]->getName()) + 2);
            std::cout << pad(formatNumber(e.getScore(static_cast<int>(i))), width);
        }
        if (status == CourseStatus::Finalized)
            std::cout << pad(formatNumber(e.getAverage()), NUMBER_WIDTH) << e.getLetterGrade() << "\n";
        else
            std::cout << pad("-", NUMBER_WIDTH) << "-\n";
    }
}

void Course::printStudentGrade(int studentID) const {
    int position = findEnrollmentIndex(studentID);
    if (position == -1)
        throw std::invalid_argument("Öğrenci bu derse kayıtlı değil.");
    const Enrollment& e = enrollments[position];

    std::cout << courseID << " " << name << " (" << statusToString(status) << ")\n";
    for (std::size_t i = 0; i < assessments.size(); ++i)
        std::cout << "  " << assessments[i]->getName() << ": "
                  << formatNumber(e.getScore(static_cast<int>(i))) << "\n";

    if (status == CourseStatus::Finalized)
        std::cout << "  Ortalama: " << formatNumber(e.getAverage())
                  << "  Harf: " << e.getLetterGrade() << "\n";
    else
        std::cout << "  Ortalama: -  Harf: -\n";
}

void Course::printProperties() const {
    std::cout << courseID << " " << name << " (" << credits << " kredi)\n"
              << "  Öğretim elemanı : " << instructor->getName() << "\n"
              << "  Durum           : " << statusToString(status) << "\n"
              << "  Kontenjan       : " << enrollments.size() << "/" << capacity << "\n"
              << "  Toplam ağırlık  : " << formatNumber(getTotalWeight()) << "\n";
    for (std::size_t i = 0; i < assessments.size(); ++i)
        std::cout << "    " << i + 1 << ". " << assessments[i]->getName()
                  << " (%" << formatNumber(assessments[i]->getWeight()) << ")\n";
}

int Course::getID() const { return courseID; }
const std::string& Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
CourseStatus Course::getStatus() const { return status; }
Instructor* Course::getInstructor() const { return instructor; }
const std::vector<Assessment*>& Course::getAssessments() const { return assessments; }
const std::vector<Enrollment>& Course::getEnrollments() const { return enrollments; }

double Course::getTotalWeight() const {
    double total = 0.0;
    for (const Assessment* a : assessments) total += a->getWeight();
    return total;
}

bool Course::isStudentEnrolled(int studentID) const {
    return findEnrollmentIndex(studentID) != -1;
}
