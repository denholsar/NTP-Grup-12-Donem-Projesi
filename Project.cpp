// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#include "Project.h"
#include <cmath>
#include <stdexcept>

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight) {
    if (!std::isfinite(bonusLimit) || bonusLimit < 0 || !std::isfinite(100 + bonusLimit)) {
        throw std::invalid_argument("Bonus puan limiti negatif veya gecersiz olamaz.");
    }
    this->bonusLimit = bonusLimit;
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

// Proje puani bonus dahil 100'den yuksek olabilir.
double Project::getMaxScore() const {
    return 100 + bonusLimit;
}

double Project::contribution(double score) const {
    validateScore(score);
    // Bonus olsa bile formülün paydasi 100 olarak kalir.
    return (getWeight() / 100.0) * score;
}
