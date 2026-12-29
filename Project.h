// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;

public:
    Project(const std::string& name, double weight, double bonusLimit = 0);

    double getBonusLimit() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
