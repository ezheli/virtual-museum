#pragma once
#include "BaseExhibit.hpp"
#include "IPreviewable.hpp"
#include "MuseumException.hpp"
#include <concepts>
#include <functional>
#include <vector>
#include <algorithm>
#include <iterator>

template<class T>
concept SelectableExhibit = std::derived_from<T, BaseExhibit> && std::derived_from<T, IPreviewable>;

template<SelectableExhibit T>
class ExhibitSelection {
    std::vector<std::shared_ptr<T>> exhibits_;
    std::function<bool(const T&)> filter_ = [](const T&) { return true; };
public:
    void Add(const std::shared_ptr<T>& exhibit) {
        if (!exhibit || FindBy(exhibit->GetId(), &T::GetId))
            throw MuseumException("Экспонат отсутствует или уже в подборке.");
        exhibits_.push_back(exhibit);
    }

    bool Remove(int id) {
        return std::erase_if(exhibits_, [id](const auto& exhibit) {
            return exhibit->GetId() == id;
        }) != 0;
    }

    void SetFilter(std::function<bool(const T&)> filter) {
        if (!filter) throw MuseumException("Фильтр не задан.");
        filter_ = std::move(filter);
    }

    std::vector<std::shared_ptr<T>> GetFiltered(ViewingDuration maximum) const {
        std::vector<std::shared_ptr<T>> result;
        std::copy_if(exhibits_.begin(), exhibits_.end(), std::back_inserter(result),
            [this, maximum](const auto& exhibit) {
                return exhibit->IsAvailable() &&
                    ViewingDuration(exhibit->GetRecommendedDuration()) <= maximum && filter_(*exhibit);
            });
        return result;
    }

    template<class TKey, class Selector>
    std::shared_ptr<T> FindBy(const TKey& key, Selector selector) const {
        auto it = std::find_if(exhibits_.begin(), exhibits_.end(), [&key, &selector](const auto& exhibit) {
            return std::invoke(selector, *exhibit) == key;
        });
        return it == exhibits_.end() ? nullptr : *it;
    }
};
