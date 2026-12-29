// Sorumlu: Yasin Koçak (Y)
// Tarih: 29.12.2026

#ifndef COURSESTATUS_H
#define COURSESTATUS_H

#include <string>

// Dersin durumu yalnızca ileri gider: Open -> Grading -> Finalized
enum class CourseStatus {
    Open,
    Grading,
    Finalized
};

inline std::string statusToString(CourseStatus status) {
    switch (status) {
        case CourseStatus::Open:      return "Açık";
        case CourseStatus::Grading:   return "Not girişi";
        case CourseStatus::Finalized: return "Kesinleşti";
    }
    return "Bilinmiyor";
}

#endif
