// Dosya: Student.cpp
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Aciklama: Student sinifi fonksiyonlari ve konsol tabanli ogrenci menusu.

#include "Student.h"
#include "Department.h"
#include "Course.h"
#include "Exceptions.h"

#include <iostream>
#include <limits>
#include <stdexcept>

Student::Student(int userID, const std::string& name,
                 const std::string& username, const std::string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) {
        throw std::invalid_argument("Maksimum kredi 0'dan buyuk olmalidir.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

void Student::setMaxCredits(int newMaxCredits) {
    if (newMaxCredits <= 0) {
        throw std::invalid_argument("Maksimum kredi 0'dan buyuk olmalidir.");
    }
    maxCredits = newMaxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

void Student::printProperties() const {
    std::cout << "ID: " << getID()
              << " | Ad Soyad: " << getName()
              << " | Rol: " << getRole()
              << " | Maks. Kredi: " << maxCredits << "\n";
}

void Student::showMenu(Department& dept) {
    int choice = 0;

    while (choice != 5) {
        std::cout << "\n========== Ogrenci Menusu ==========\n"
                  << "1. Dersleri listele\n"
                  << "2. Derse kaydol\n"
                  << "3. Dersi birak\n"
                  << "4. Derslerimi ve notlarimi goster\n"
                  << "5. Oturumu kapat\n"
                  << "Seciminiz: ";

        // Gecersiz (sayısal olmayan) girdi kontrolü
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "HATA: Lutfen 1 ile 5 arasinda bir sayi giriniz.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                dept.listCourses();
                break;
            }
            case 2: {
                int courseID;
                std::cout << "Ders kimligi: ";
                if (!(std::cin >> courseID)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "HATA: Gecersiz ders kimligi.\n";
                    break;
                }

                try {
                    // Department üzerinden kredi sınırı ve ders kaydi denetlenir
                    dept.enroll(this, courseID);
                    Course* c = dept.findCourse(courseID);
                    std::cout << c->getID() << " " << c->getName()
                              << " (" << c->getCredits()
                              << " kredi) dersine kaydoldunuz.\n";
                    std::cout << "Toplam kredi: " << dept.totalCredits(getID())
                              << "/" << maxCredits << "\n";
                } catch (const std::exception& e) {
                    std::cout << "HATA: " << e.what() << "\n";
                }
                break;
            }
            case 3: {
                int courseID;
                std::cout << "Birakilacak ders kimligi: ";
                if (!(std::cin >> courseID)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "HATA: Gecersiz ders kimligi.\n";
                    break;
                }

                try {
                    Course* c = dept.findCourse(courseID);
                    dept.drop(getID(), courseID);
                    std::cout << c->getID() << " " << c->getName()
                              << " dersi birakildi.\n";
                    std::cout << "Toplam kredi: " << dept.totalCredits(getID())
                              << "/" << maxCredits << "\n";
                } catch (const std::exception& e) {
                    std::cout << "HATA: " << e.what() << "\n";
                }
                break;
            }
            case 4: {
                dept.printStudentCoursesAndGrades(getID());
                break;
            }
            case 5: {
                std::cout << "Oturum kapatildi.\n";
                break;
            }
            default: {
                std::cout << "HATA: Gecersiz secim! Lutfen tekrar deneyiniz.\n";
                break;
            }
        }
    }
}