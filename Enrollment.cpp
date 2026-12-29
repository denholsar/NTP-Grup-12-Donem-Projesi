//152120251033 Hasancan Kasli   28.12.2026

#include "Enrollment.h"
#include "Assessment.h"
#include <algorithm>//min icin
#include <cmath>//round icin
#include <stdexcept>//out of range icin

void Enrollment::setScore(int index,double score){
    if(index<0) throw out_of_range("Gecersiz degerlendirme sirasi");
    if(index>=static_cast<int>(scores.size())) scores.resize(index+1,0.0);//direkt scores.size kullanirsak size_t verir static cast ile inte ceviririz
    scores[index]=score;
}

double Enrollment::calculateAverage(const vector<Assessment*>& assessments){
    double total=0.0;
    for(size_t i=0;i<assessments.size();i++){
        double score =i<scores.size()? scores[i]:0.0;
        total += assessments[i]->contribution(score);
    }
    total= min(total,100.0);//kucuk degeri dondurur yani total>100 ise 100 dondurur
    average=round(total*100.0)/100.0;//virgulden sonra iki basamak kalmasi icin gerekli
    return average;
}

bool Enrollment::isPassed(const vector<Assessment*>& assessments) const{
    for(size_t i=0;i<assessments.size();i++){
        double score =i<scores.size()? scores[i]:0.0;
        if(!assessments[i]->isPassing(score)) return false;
    }
    return true;
}
void Enrollment::setLetterGrade(const string& g) { letterGrade = g; }
Student* Enrollment::getStudent() const { return student; }
const vector<double>& Enrollment::getScores() const { return scores; }
double Enrollment::getAverage() const { return average; }
const string& Enrollment::getLetterGrade() const { return letterGrade; }
double Enrollment::getScore(int index) const {
    if (index < 0 || index >= static_cast<int>(scores.size()))
        return 0.0;
    return scores[index];
}
