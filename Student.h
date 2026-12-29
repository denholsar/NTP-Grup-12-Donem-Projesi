// Dosya: Student.h
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Aciklama: User sinifindan tureyen Student sinifi ve ogrenci menusu tanimi.

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    int maxCredits; // dönemde alınabilecek en çok kredi

public:
    // Yapıcı ve yıkıcı fonk.
    Student(int userID, const std::string& name,
            const std::string& username, const std::string& password,
            int maxCredits = 30);
    ~Student() override = default;

    // Getter ve Setter
    int getMaxCredits() const;
    void setMaxCredits(int newMaxCredits);

    // User sınıfından override edilen polimorfik fonksiyonlar
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif