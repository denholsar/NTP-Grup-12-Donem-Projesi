// Dosya: Exceptions.h
// Yazar: Deniz Arda Karanfil
// Tarih: 29.12.2026
// Açıklama: Ders Kayıt ve Not Sistemi için özel hata (exception) sınıfları.

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Hatalı kullanıcı adı veya şifre durumunda fırlatılır.
class AuthenticationException : public std::runtime_error {
public:
    explicit AuthenticationException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// Verilen courseID ile eşleşen ders bulunamadığında fırlatılır.
class CourseNotFoundException : public std::runtime_error {
public:
    explicit CourseNotFoundException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// Öğrencinin toplam kredisi maxCredits değerini aştığında fırlatılır.
class CreditLimitExceededException : public std::runtime_error {
public:
    explicit CreditLimitExceededException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// Dersin öğrenci kapasitesi dolduğunda fırlatılır.
class CapacityExceededException : public std::runtime_error {
public:
    explicit CapacityExceededException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// Öğrenci aynı derse ikinci kez kaydolmaya çalıştığında fırlatılır.
class DuplicateEnrollmentException : public std::runtime_error {
public:
    explicit DuplicateEnrollmentException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// Ders durumu (Open/Grading/Finalized) işleme uygun olmadığında fırlatılır.
class InvalidCourseStateException : public std::runtime_error {
public:
    explicit InvalidCourseStateException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// Öğrenci kayıtlı olmadığı bir dersi bırakmaya çalıştığında fırlatılır.
class EnrollmentNotFoundException : public std::runtime_error {
public:
    explicit EnrollmentNotFoundException(const std::string& msg)
        : std::runtime_error(msg) {}
};

#endif