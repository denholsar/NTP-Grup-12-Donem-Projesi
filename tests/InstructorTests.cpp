// Sorumlu: Buğra Yılmaz (B)
// Tarih: 30.12.2026
// Bu test diger uyelerin gercek kodlari olmadan izole calisir.
// tests/stubs yalnizca test icin kullanilir.
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "PassFailGrading.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    Instructor first(1, "Ali Kaya", "ali", "123", "Dr.");
    Instructor second(2, "Ayse Er", "ayse", "456", "Doc.");

    Course own(101, &first);
    Course foreign(102, &second);
    Student student(1001, "Can Er");
    own.enroll(&student);

    Department dept;
    dept.addCourse(&own);
    dept.addCourse(&foreign);

    // Gercek kullanici girdisi yerine otomatik menu secimleri.
    // 1: listele; 2-7: baska ogretim elemaninin dersinde islem denemeleri.
    // Daha sonra kendi dersinde her secenek tek tek denenir.
    istringstream input(
        "1\n"
        "2\n102\n3\n102\n4\n102\n5\n102\n6\n102\n7\n102\n"
        "5\n0\n2\n101\n0\n3\n101\n0\n"
        "5\n101\n6\n101\n"
        "2\n101\n1\nMidterm\n30\n40\n"
        "2\n101\n2\nHomework\n20\n10\n"
        "2\n101\n3\nProject\n50\n10\n"
        "2\n101\n"
        "3\n101\n1\n3\n101\n2\n"
        "4\n101\n"
        "5\n101\n0\n5\n101\n9999\n"
        "5\n101\n1001\n4\n"
        "5\n101\n1001\n0\n"
        "5\n101\n1001\n3\n-1\n"
        "5\n101\n1001\n1\n150\n"
        "6\n101\nx\nH\n"
        "5\n101\n1001\n3\n105\n"
        "6\n101\ne\n5\n101\n7\n101\n8\n");
    ostringstream output;

    streambuf* oldInput = cin.rdbuf(input.rdbuf());
    streambuf* oldOutput = cout.rdbuf(output.rdbuf());
    auto flags = cout.flags();
    auto precision = cout.precision();
    const User& user = first;
    user.printProperties();
    first.showMenu(dept);
    cin.rdbuf(oldInput);
    cout.rdbuf(oldOutput);

    int failed = 0;
    auto check = [&](bool condition, const char* test) {
        cout << (condition ? "PASS: " : "FAIL: ") << test << "\n";
        if (!condition) failed++;
    };

    check(first.getRole() == "Instructor" && first.getTitle() == "Dr.",
          "Instructor rol ve unvan");
    check(own.propertiesPrinted == 1 && foreign.propertiesPrinted == 0,
          "Yalnizca kendi dersleri listelenir");
    check(foreign.added == 0 && foreign.policies == 0 &&
          foreign.started == 0 && foreign.scored == 0 &&
          foreign.finalized == 0 && foreign.printed == 0,
          "Baska ogretim elemaninin dersindeki 6 islem engellendi");
    check(own.added == 3, "Uc degerlendirme turu eklendi");
    check(own.policies == 2, "Politika degisimi");
    check(dynamic_cast<const PassFailGrading*>(own.getPolicy()) != nullptr,
          "Secilen politika menu kapandiktan sonra da gecerli");
    check(user.getRole() == "Instructor" && output.str().find("Dr. Ali Kaya") != string::npos,
          "Const User uzerinden rol ve bilgiler");
    check(own.started == 1, "Not girisi baslatildi");
    check(own.scored == 1 && own.lastStudent == 1001 &&
          own.lastIndex == 2 && own.lastScore == 105,
          "Gecersiz not reddedildi ve bonus not dogru indexe girdi");
    check(own.finalized == 1 && own.printed == 1,
          "Kesinlestirme ve not listesine baglanti");
    check(output.str().find("Bu ders size ait degil") != string::npos &&
          output.str().find("Gecersiz not") != string::npos,
          "Kullaniciya hata mesajlari gosterildi");

    check(output.str().find("Gecersiz degerlendirme secimi") != string::npos,
          "Gecersiz secim reddedildi");
    check(output.str().find("Midterm (Maksimum: 100.00)") != string::npos &&
          output.str().find("Not kaydedildi: 105.00") != string::npos,
          "Puanlar iki ondalik basamakla gosterildi");
    check(cout.flags() == flags && cout.precision() == precision,
          "Menu cikisinda yazdirma ayarlari korundu");
    const string log = output.str();
    check(log.find("101 - Test Dersi") != string::npos &&
          log.find("102 - Test Dersi") == string::npos, "Ders seciminde yetki");
    check(log.find("1001 - Can Er") != string::npos &&
          log.find("Bu ogrenci derse kayitli degil") != string::npos, "Ogrenci secimi");
    check(log.find("Once 4.") != string::npos && log.find("Notlar kesinlesti.") != string::npos,
          "Ders durumuna gore erken uyari");
    check(log.find("Project (Proje)") != string::npos &&
          log.find("0.00 - 110.00") != string::npos &&
          log.find("Can Er - Project - Not kaydedildi: 105.00") != string::npos, "Not ozeti");
    check(log.find("Lutfen E, H veya 0") != string::npos &&
          log.find("Kesinlestirme iptal edildi") != string::npos, "Gecersiz onay ve iptal");
    check(log.find("Sinav (Exam)") != string::npos && log.find("YT/YZ") != string::npos,
          "Turkce secenekler");
    check(log.find("Kalan agirlik: %70.00") != string::npos &&
          log.find("Yeni degerlendirme eklenemez") != string::npos, "Kalan agirlik");
    check(log.find("Oturum kapatildi") != string::npos && own.scored == 1 &&
          own.added == 3 && own.policies == 2, "Geri donuslerde veri korunur");
    cout << "\n" << (22 - failed) << "/22 test basarili.\n";
    return failed == 0 ? 0 : 1;
}
