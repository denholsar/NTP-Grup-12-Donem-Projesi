// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#include "Exam.h"
#include <cmath>
#include <stdexcept>

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight) {
    if (!std::isfinite(minScore) || minScore < 0 || minScore > 100) {
        throw std::invalid_argument("Minimum sinav notu 0 ile 100 arasinda olmalidir.");
    }
    this->minScore = minScore;
}

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100;
}

// Sinavlar 100 puan uzerinden hesaplanir.
double Exam::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100;
}

// Sinav icin minimum not sarti varsa bu sart kontrol edilir.
bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}
