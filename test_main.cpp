// Dosya: test_main.cpp
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Açıklama: User, Student ve Department sınıfları için bireysel test programı.

#include "Department.h"
#include "Student.h"
#include "Course.h"
#include "Exceptions.h"

#include <iostream>

int main() {
    Department dept("Bilgisayar Muhendisligi");

    // Örnek öğrenciler (kredi sınırı testini net görmek için biri 10 kredilik)
    Student* ali = new Student(1001, "Ali Kaya", "akaya", "12345", 10);
    Student* ayse = new Student(1002, "Ayse Demir", "ademir", "54321", 30);
    dept.addUser(ali);
    dept.addUser(ayse);

    // Örnek dersler
    dept.addCourse(new Course(101, "Nesne Tabanli Programlama I", 4, 2));
    dept.addCourse(new Course(102, "Veri Yapilari", 4, 2));
    dept.addCourse(new Course(103, "Ayrik Matematik", 4, 2));

    std::cout << "=== TEST 1: Basarili Giris ===\n";
    try {
        User* loggedIn = dept.login("akaya", "12345");
        std::cout << "Giris Basarili: " << loggedIn->getName()
                  << " (" << loggedIn->getRole() << ")\n";
        loggedIn->printProperties();
    } catch (const std::exception& e) {
        std::cout << "HATA: " << e.what() << "\n";
    }

    std::cout << "\n=== TEST 2: Basarisiz Giris ===\n";
    try {
        dept.login("akaya", "yanlis_sifre");
    } catch (const AuthenticationException& e) {
        std::cout << "Beklenen Hata Yakalandi: " << e.what() << "\n";
    }

    std::cout << "\n=== TEST 3: Bulunamayan Ders ===\n";
    try {
        dept.findCourse(999);
    } catch (const CourseNotFoundException& e) {
        std::cout << "Beklenen Hata Yakalandi: " << e.what() << "\n";
    }

    std::cout << "\n=== TEST 4: Basarili Kayit ===\n";
    try {
        dept.enroll(ali, 101); // 4 kredi
        dept.enroll(ali, 102); // 4 kredi -> toplam 8/10
        std::cout << "101 ve 102 derslerine kayit basarili.\n";
        std::cout << "Ali toplam kredi: " << dept.totalCredits(ali->getID())
                  << "/" << ali->getMaxCredits() << "\n";
    } catch (const std::exception& e) {
        std::cout << "HATA: " << e.what() << "\n";
    }

    std::cout << "\n=== TEST 5: Kredi Sinirini Asan Kayit ===\n";
    try {
        dept.enroll(ali, 103); // 8 + 4 = 12 > 10 -> reddedilmeli
    } catch (const CreditLimitExceededException& e) {
        std::cout << "Beklenen Hata Yakalandi: " << e.what() << "\n";
        std::cout << "Kredi degismedi: " << dept.totalCredits(ali->getID())
                  << "/" << ali->getMaxCredits() << "\n";
    }

    std::cout << "\n=== TEST 6: Ders Birakma ===\n";
    try {
        dept.drop(ali->getID(), 102);
        std::cout << "102 dersi birakildi. Guncel toplam kredi: "
                  << dept.totalCredits(ali->getID())
                  << "/" << ali->getMaxCredits() << "\n";
    } catch (const std::exception& e) {
        std::cout << "HATA: " << e.what() << "\n";
    }

    // Etkileşimli öğrenci menüsünü denemek istersen aşağıdaki satırın yorumunu kaldır:
    // ali->showMenu(dept);

    return 0;
}