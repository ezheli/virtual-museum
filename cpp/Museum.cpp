#include "Museum.hpp"
#include <iostream>
#include <utility>

int Museum::lastId_ = 0;
Museum::Museum(std::string name, std::string description)
    : id_(++lastId_), name_(std::move(name)), description_(std::move(description)) {
    std::cout << "Museum: " << name_ << '\n';
}
Museum::~Museum() {
    for (const auto& exhibit : exhibits_) {
        if (exhibit->IsAvailable()) exhibit->Archive();
        exhibit->museumId_ = 0;
    }
    std::cout << "~Museum: " << name_ << '\n';
}
int Museum::GetId() const { return id_; }
void Museum::ShowCatalog() const {
    std::cout << "Каталог музея:\n";
    for (const auto& exhibit : exhibits_)
        std::cout << exhibit->Describe() << '\n';
}
int Museum::AddHall(const std::string& name, const std::string& description) {
    auto hall = std::make_unique<Hall>(name, description);
    int id = hall->GetId();
    halls_.push_back(std::move(hall));
    return id;
}
bool Museum::RegisterExhibit(const std::shared_ptr<BaseExhibit>& exhibit) {
    if (!exhibit || exhibit->museumId_ != 0 || exhibit->GetStatus() != ExhibitStatus::Created) return false;
    exhibits_.push_back(exhibit);
    exhibit->museumId_ = id_;
    return true;
}
std::shared_ptr<BaseExhibit> Museum::FindExhibit(int id) const {
    for (const auto& exhibit : exhibits_)
        if (exhibit->GetId() == id) return exhibit;
    return {};
}
std::optional<std::size_t> Museum::FindHall(int id) const {
    for (std::size_t i = 0; i < halls_.size(); ++i)
        if (halls_[i]->GetId() == id) return i;
    return std::nullopt;
}
std::optional<std::size_t> Museum::FindPlacement(int exhibitId) const {
    for (std::size_t i = 0; i < halls_.size(); ++i)
        if (halls_[i]->ContainsExhibit(exhibitId)) return i;
    return std::nullopt;
}
bool Museum::PlaceExhibit(int exhibitId, int hallId) {
    const auto exhibit = FindExhibit(exhibitId);
    auto hall = FindHall(hallId);
    if (!exhibit || !hall || FindPlacement(exhibitId) || exhibit->GetStatus() != ExhibitStatus::Created)
        return false;
    halls_[*hall]->AddExhibit(exhibit);
    return true;
}
bool Museum::MoveExhibit(int exhibitId, int hallId) {
    const auto exhibit = FindExhibit(exhibitId);
    auto current = FindPlacement(exhibitId);
    auto target = FindHall(hallId);
    if (!exhibit || !current || !target || current == target) return false;
    halls_[*target]->AddExhibit(exhibit);
    halls_[*current]->RemoveExhibit(exhibitId);
    return true;
}
bool Museum::DisplayExhibit(int exhibitId) {
    const auto exhibit = FindExhibit(exhibitId);
    return exhibit && FindPlacement(exhibitId) && exhibit->Display();
}
bool Museum::ArchiveExhibit(int exhibitId) {
    const auto exhibit = FindExhibit(exhibitId);
    auto hall = FindPlacement(exhibitId);
    if (!exhibit || !hall || !exhibit->Archive()) return false;
    halls_[*hall]->RemoveExhibit(exhibitId);
    return true;
}
void Museum::ShowHall(int hallId) const {
    if (const auto hall = FindHall(hallId)) {
        std::cout << "Зал: " << halls_[*hall]->GetName() << '\n';
        for (const auto& exhibit : halls_[*hall]->GetDisplayedExhibits())
            std::cout << exhibit->Describe() << '\n';
    }
}

