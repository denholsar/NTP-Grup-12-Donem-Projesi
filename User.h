// Dosya: User.h
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Açıklama: Sisteme giriş yapan kullanıcılar için soyut (abstract) temel sınıf.

#ifndef USER_H
#define USER_H

#include <string>

// Döngüsel include sorununu önlemek için ileri bildirim (forward declaration)
class Department;

class User {
private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:
    // Yapıcı fonksiyon
    User(int userID, const std::string& name,
         const std::string& username, const std::string& password);

    // Polimorfik silme işlemlerinde bellek sızıntısını önlemek için sanal (virtual) yıkıcı fonksiyon
    virtual ~User() = default;

    // Getter ve Setter fonksiyonları
    int getID() const;
    std::string getName() const;
    std::string getUsername() const;

    void setName(const std::string& name);
    void setPassword(const std::string& password);

    // Giriş bilgilerini doğrular
    bool checkAccount(const std::string& user, const std::string& pass) const;

    // Alt sınıfların (Student, Instructor) yeniden tanımlaması (override) gereken saf sanal fonksiyonlar
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif