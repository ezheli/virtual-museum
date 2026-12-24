#pragma once
#include "MuseumException.hpp"

class ViewingDuration {
    int seconds_;
public:
    explicit ViewingDuration(int seconds = 0) : seconds_(seconds) {
        if (seconds < 0) throw MuseumException("Длительность не может быть отрицательной.");
    }
    int GetSeconds() const { return seconds_; }
};

