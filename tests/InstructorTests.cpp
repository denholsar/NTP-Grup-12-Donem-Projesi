// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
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

    Department dept;
    dept.addCourse(&own);
    dept.addCourse(&foreign);

    // Gercek kullanici girdisi yerine otomatik menu secimleri.
    // 1: listele; 2-7: baska ogretim elemaninin dersinde islem denemeleri.
    // Daha sonra kendi dersinde her secenek tek tek denenir.
    istringstream input(
        "1\n"
        "2\n102\n3\n102\n4\n102\n5\n102\n6\n102\n7\n102\n"
        "2\n101\n1\nMidterm\n30\n40\n"
        "2\n101\n2\nHomework\n20\n10\n"
        "2\n101\n3\nProject\n50\n10\n"
        "3\n101\n1\n3\n101\n2\n"
        "4\n101\n"
        "5\n101\n1001\n0\n"
        "5\n101\n1001\n1\n150\n"
        "5\n101\n1001\n3\n105\n"
        "6\n101\n7\n101\n8\n");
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
    cout << "\n" << (14 - failed) << "/14 test basarili.\n";
    return failed == 0 ? 0 : 1;
}
