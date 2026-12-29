//152120251033 Hasancan Kasli   28.12.2026

#include  "PassFailGrading.h"

string PassFailGrading::letterFor(double average,bool passed)const{
        if(average>=60 && passed) return "YT";
           else return "YZ";
}