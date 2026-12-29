// Dosya: Department.cpp
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Aciklama: Department sinifinin uye fonksiyon gerceklemeleri.

#include "Department.h"
#include <iostream>
#include <stdexcept>

Department::Department(const std::string& name) : name(name) {}

Department::~Department() {
    // Composition ilişkisi gereği tutulan User ve Course nesneleri serbest bırakılır
    for (User* u : users) {
        delete u;
    }
    users.clear();

    for (Course* c : courses) {
        delete c;
    }
    courses.clear();
}

std::string Department::getName() const {
    return name;
}

void Department::addUser(User* user) {
    if (user == nullptr) {
        throw std::invalid_argument("Bos kullanici eklenemez.");
    }
    if (findByID(users, user->getID()) != nullptr) {
        throw std::invalid_argument("Bu userID ile kayitli kullanici zaten var.");
    }
    users.push_back(user);
}

void Department::addCourse(Course* course) {
    if (course == nullptr) {
        throw std::invalid_argument("Bos ders eklenemez.");
    }
    if (findByID(courses, course->getID()) != nullptr) {
        throw std::invalid_argument("Bu courseID ile kayitli ders zaten var.");
    }
    courses.push_back(course);
}

const std::vector<User*>& Department::getUsers() const {
    return users;
}

const std::vector<Course*>& Department::getCourses() const {
    return courses;
}

User* Department::login(const std::string& user, const std::string& pass) const {
    for (User* u : users) {
        if (u != nullptr && u->checkAccount(user, pass)) {
            return u;
        }
    }
    throw AuthenticationException("Hatali kullanici adi veya sifre!");
}

Course* Department::findCourse(int courseID) const {
    Course* found = findByID(courses, courseID);
    if (found == nullptr) {
        throw CourseNotFoundException(
            "Ders bulunamadi! CourseID: " + std::to_string(courseID));
    }
    return found;
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (const Course* c : courses) {
        if (c != nullptr && c->isStudentEnrolled(studentID)) {
            total += c->getCredits();
        }
    }
    return total;
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw std::invalid_argument("Gecersiz ogrenci nesnesi.");
    }

    // 1. Dersin varlığını denetle (yoksa CourseNotFoundException gönderir)
    Course* course = findCourse(courseID);

    // 2. Ders açık değilse veya öğrenci zaten kayıtlıysa veriyi değiitirmeden reddet
    if (course->getStatus() != CourseStatus::Open) {
        throw InvalidCourseStateException(
            "Ders kayda acik degil! Kayit yalnizca Open durumunda yapilabilir.");
    }
    if (course->isStudentEnrolled(s->getID())) {
        throw DuplicateEnrollmentException(
            "Ogrenci bu derse (" + std::to_string(courseID) + ") zaten kayitli!");
    }

    // 3. Kredi sınırını denetle (Kural 2)
    int currentCredits = totalCredits(s->getID());
    if (currentCredits + course->getCredits() > s->getMaxCredits()) {
        throw CreditLimitExceededException(
            "Kredi siniri asildi! (Mevcut: " + std::to_string(currentCredits) +
            ", Ders: " + std::to_string(course->getCredits()) +
            ", En fazla: " + std::to_string(s->getMaxCredits()) + " kredi)");
    }

    // 4. Kapasite ve kayıt işlemini Y'nin Course sınıfına devret (Kural 1)
    course->enroll(s);
}

void Department::drop(int studentID, int courseID) {
    Course* course = findCourse(courseID);
    course->drop(studentID);
}

void Department::listCourses() const {
    std::cout << "\n--- " << name << " Ders Listesi ---\n";
    if (courses.empty()) {
        std::cout << "Acilan ders bulunmamaktadir.\n";
        return;
    }
    for (const Course* c : courses) {
        if (c != nullptr) {
            c->printProperties();
        }
    }
}

void Department::printStudentCoursesAndGrades(int studentID) const {
    std::cout << "\n--- Kayitli Derslerim ve Notlarim ---\n";
    bool hasCourse = false;
    for (const Course* c : courses) {
        if (c != nullptr && c->isStudentEnrolled(studentID)) {
            c->printStudentGrade(studentID);
            hasCourse = true;
        }
    }
    if (!hasCourse) {
        std::cout << "Henuz hicbir derse kayitli degilsiniz.\n";
    } else {
        std::cout << "Toplam Kayitli Kredi: " << totalCredits(studentID) << "\n";
    }
}