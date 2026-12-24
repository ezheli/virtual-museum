#pragma once
#include "MuseumException.hpp"
#include <concepts>
#include <initializer_list>
#include <type_traits>

template<class T>
concept DurationNumber = (std::integral<T> || std::floating_point<T>)
                         && !std::same_as<T, bool>;

template<DurationNumber T>
double AverageDuration(std::initializer_list<T> samples) {
    if (samples.size() == 0) throw MuseumException("Нет данных для среднего времени.");
    long double sum = 0;
    for (T value : samples) sum += static_cast<long double>(value);
    return static_cast<double>(sum / samples.size());
}
