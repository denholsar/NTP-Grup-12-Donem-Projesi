// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#include "Homework.h"
#include <cmath>
#include <stdexcept>

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight) {
    // Sifir veya negatif maksimum puan, hesaplamayi gecersiz kilar.
    if (!std::isfinite(maxScore) || maxScore <= 0) {
        throw std::invalid_argument("Odevin maksimum puani 0'dan buyuk olmalidir.");
    }
    this->maxScore = maxScore;
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    validateScore(score);
    // Once puan oranini hesaplayarak ara carpimin tasmasini onle.
    return getWeight() * (score / maxScore);
}
