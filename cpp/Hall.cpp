#include "Diagnostics.hpp"
#include "Hall.hpp"
#include <algorithm>
#include <iterator>
#include <iostream>
#include <utility>

int Hall::lastId_ = 0;
Hall::Hall(std::string name, std::string description)
    : id_(++lastId_), name_(std::move(name)), description_(std::move(description)) {
    if (traceLifetime) std::cout << "Hall: " << name_ << '\n';
}
Hall::~Hall() noexcept { if (traceLifetime) std::cout << "~Hall: " << name_ << '\n'; }
int Hall::GetId() const { return id_; }
const std::string& Hall::GetName() const { return name_; }
void Hall::AddExhibit(const std::shared_ptr<BaseExhibit>& exhibit) { exhibits_.push_back(exhibit); }
void Hall::RemoveExhibit(int id) {
    std::erase_if(exhibits_, [id](const auto& weak) {
        auto exhibit = weak.lock();
        return !exhibit || exhibit->GetId() == id;
    });
}
bool Hall::ContainsExhibit(int id) const {
    return std::any_of(exhibits_.begin(), exhibits_.end(), [id](const auto& weak) {
        auto exhibit = weak.lock();
        return exhibit && exhibit->GetId() == id;
    });
}
std::vector<std::shared_ptr<BaseExhibit>> Hall::GetExhibits() const {
    std::vector<std::shared_ptr<BaseExhibit>> result;
    for (const auto& weak : exhibits_)
        if (auto exhibit = weak.lock()) result.push_back(std::move(exhibit));
    return result;
}
std::vector<std::shared_ptr<BaseExhibit>> Hall::GetDisplayedExhibits() const {
    auto all = GetExhibits();
    std::vector<std::shared_ptr<BaseExhibit>> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
        [](const auto& exhibit) { return exhibit->IsAvailable(); });
    return result;
}
