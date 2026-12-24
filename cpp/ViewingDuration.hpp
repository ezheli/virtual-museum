#pragma once
#include "MuseumException.hpp"
#include <compare>
#include <limits>
#include <ostream>

class ViewingDuration {
    int seconds_;
public:
    explicit ViewingDuration(int seconds = 0) : seconds_(seconds) {
        if (seconds < 0) throw MuseumException("Длительность не может быть отрицательной.");
    }
    int GetSeconds() const noexcept { return seconds_; }

    bool operator==(const ViewingDuration&) const noexcept = default;
    auto operator<=>(const ViewingDuration&) const noexcept = default;

    ViewingDuration& operator+=(ViewingDuration other) {
        if (other.seconds_ > std::numeric_limits<int>::max() - seconds_)
            throw MuseumException("Суммарная длительность слишком велика.");
        seconds_ += other.seconds_;
        return *this;
    }
    ViewingDuration operator+(ViewingDuration other) const {
        auto result = *this;
        result += other;
        return result;
    }
    friend std::ostream& operator<<(std::ostream& out, ViewingDuration duration) {
        return out << duration.seconds_ / 60 << ':'
                   << (duration.seconds_ % 60 < 10 ? "0" : "") << duration.seconds_ % 60;
    }
};
