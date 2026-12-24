#pragma once
#include "BaseExhibit.hpp"
#include "IPreviewable.hpp"
#include "MuseumException.hpp"
#include <concepts>
#include <functional>
#include <vector>

template<class T>
concept SelectableExhibit = std::derived_from<T, BaseExhibit> && std::derived_from<T, IPreviewable>;

template<SelectableExhibit T>
class ExhibitSelection {
    std::vector<std::shared_ptr<T>> exhibits_;
public:
    void Add(const std::shared_ptr<T>& exhibit) {
        if (!exhibit || FindBy(exhibit->GetId(), &T::GetId))
            throw MuseumException("Экспонат отсутствует или уже в подборке.");
        exhibits_.push_back(exhibit);
    }

    bool Remove(int id) {
        for (auto it = exhibits_.begin(); it != exhibits_.end(); ++it) {
            if ((*it)->GetId() == id) {
                exhibits_.erase(it);
                return true;
            }
        }
        return false;
    }

    std::vector<std::shared_ptr<T>> GetFiltered(ViewingDuration maximum) const {
        std::vector<std::shared_ptr<T>> result;
        for (const auto& exhibit : exhibits_) {
            if (exhibit->IsAvailable() && ViewingDuration(exhibit->GetRecommendedDuration()) <= maximum)
                result.push_back(exhibit);
        }
        return result;
    }

    template<class TKey, class Selector>
    std::shared_ptr<T> FindBy(const TKey& key, Selector selector) const {
        for (const auto& exhibit : exhibits_)
            if (std::invoke(selector, *exhibit) == key) return exhibit;
        return {};
    }
};
