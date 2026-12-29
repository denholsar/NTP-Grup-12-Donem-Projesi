//152120251033 Hasancan Kasli   28.12.2026

#ifndef LETTERGRADING_H
#define LETTERGRADING_H
#include "GradingPolicy.h"

class LetterGrading:public GradingPolicy{
    public:
    string letterFor(double average, bool passed) const override;
};


#endif