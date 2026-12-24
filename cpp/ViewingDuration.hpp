#pragma once
#include <algorithm>

class ViewingDuration {
    int seconds_;
public:
    explicit ViewingDuration(int seconds = 0) : seconds_(std::max(0, seconds)) {}
    int GetSeconds() const { return seconds_; }
};

