// Dosya: User.cpp
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Aciklama: User abstract sinifinin uye fonksiyon gerceklemeleri.

#include "User.h"
#include <stdexcept>

User::User(int userID, const std::string& name,
           const std::string& username, const std::string& password)
    : userID(userID), name(name), username(username), password(password) {
    if (userID <= 0) {
        throw std::invalid_argument("Kullanici kimligi (userID) pozitif olmalidir.");
    }
    if (username.empty() || password.empty()) {
        throw std::invalid_argument("Kullanici adi ve sifre bos olamaz.");
    }
}

int User::getID() const {
    return userID;
}

std::string User::getName() const {
    return name;
}

std::string User::getUsername() const {
    return username;
}

void User::setName(const std::string& newName) {
    if (!newName.empty()) {
        name = newName;
    }
}

void User::setPassword(const std::string& newPassword) {
    if (!newPassword.empty()) {
        password = newPassword;
    }
}

bool User::checkAccount(const std::string& user, const std::string& pass) const {
    return (username == user && password == pass);
}