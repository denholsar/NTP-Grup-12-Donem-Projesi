// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#include "Assessment.h"
#include <cmath>
#include <stdexcept>

Assessment::Assessment(const std::string& name, double weight) {
    // Tek bir degerlendirme agirligi pozitif ve en fazla 100 olabilir.
    if (!std::isfinite(weight) || weight <= 0 || weight > 100) {
        throw std::invalid_argument("Agirlik 0'dan buyuk ve en fazla 100 olmalidir.");
    }
    this->name = name;
    this->weight = weight;
}

Assessment::~Assessment() {
}

std::string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

// Ust sinif, alt sinifin maksimum puanina gore notu kontrol eder.
void Assessment::validateScore(double score) const {
    if (!std::isfinite(score) || score < 0 || score > getMaxScore()) {
        throw std::out_of_range("Gecersiz not: puan izin verilen aralikta degil.");
    }
}

bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}
