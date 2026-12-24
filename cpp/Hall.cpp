#include "Hall.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

int Hall::lastId_ = 0;
Hall::Hall(std::string name, std::string description)
    : id_(++lastId_), name_(std::move(name)), description_(std::move(description)) {
    std::cout << "Hall: " << name_ << '\n';
}
Hall::~Hall() noexcept { std::cout << "~Hall: " << name_ << '\n'; }
int Hall::GetId() const { return id_; }
const std::string& Hall::GetName() const { return name_; }
void Hall::AddExhibit(const std::shared_ptr<BaseExhibit>& exhibit) { exhibits_.push_back(exhibit); }
void Hall::RemoveExhibit(int id) {
    for (auto it = exhibits_.begin(); it != exhibits_.end();) {
        const auto exhibit = it->lock();
        if (!exhibit || exhibit->GetId() == id)
            it = exhibits_.erase(it);
        else
            ++it;
    }
}
bool Hall::ContainsExhibit(int id) const {
    for (const auto& weak : exhibits_)
        if (const auto exhibit = weak.lock(); exhibit && exhibit->GetId() == id) return true;
    return false;
}
std::vector<std::shared_ptr<BaseExhibit>> Hall::GetExhibits() const {
    std::vector<std::shared_ptr<BaseExhibit>> result;
    for (const auto& weak : exhibits_)
        if (auto exhibit = weak.lock()) result.push_back(std::move(exhibit));
    return result;
}
std::vector<std::shared_ptr<BaseExhibit>> Hall::GetDisplayedExhibits() const {
    std::vector<std::shared_ptr<BaseExhibit>> result;
    for (const auto& exhibit : GetExhibits())
        if (exhibit->IsAvailable()) result.push_back(exhibit);
    return result;
}

