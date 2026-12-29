// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;

public:
    Exam(const std::string& name, double weight, double minScore = 0);

    double getMinScore() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif
