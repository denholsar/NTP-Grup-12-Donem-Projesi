//152120251033 Hasancan Kasli   28.12.2026

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H
#include <string>
using namespace std;

class GradingPolicy{
    public:
    virtual ~GradingPolicy() {}
    virtual string letterFor(double average,bool passed) const=0;
};


#endif