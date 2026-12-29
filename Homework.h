// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore;

public:
    Homework(const std::string& name, double weight, double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
