// Sorumlu: Buğra Yılmaz (B)
// Tarih: 29.12.2026
#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

class Assessment {
private:
    std::string name;
    double weight;

public:
    Assessment(const std::string& name, double weight);
    virtual ~Assessment();

    std::string getName() const;
    double getWeight() const;
    virtual double getMaxScore() const = 0;
    void validateScore(double score) const;
    virtual double contribution(double score) const = 0;
    virtual bool isPassing(double score) const;
};

#endif
