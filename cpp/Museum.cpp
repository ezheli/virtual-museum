#include "Diagnostics.hpp"
#include "Museum.hpp"
#include "MuseumException.hpp"
#include <iostream>
#include <algorithm>
#include <iterator>
#include <utility>

int Museum::lastId_ = 0;
Museum::Museum(std::string name, std::string description)
    : id_(++lastId_), name_(std::move(name)), description_(std::move(description)) {
    if (traceLifetime) std::cout << "Museum: " << name_ << '\n';
}
Museum::~Museum() noexcept {
    for (const auto& exhibit : exhibits_) {
        if (exhibit->IsAvailable()) exhibit->status_ = ExhibitStatus::Archived;
        exhibit->museumId_ = 0;
    }
    if (traceLifetime) std::cout << "~Museum: " << name_ << '\n';
}
int Museum::GetId() const { return id_; }
void Museum::ShowCatalog() const {
    std::cout << "Каталог музея:\n";
    for (const auto& exhibit : exhibits_)
        std::cout << *exhibit << '\n';
}
int Museum::AddHall(const std::string& name, const std::string& description) {
    auto hall = std::make_unique<Hall>(name, description);
    int id = hall->GetId();
    halls_.emplace(id, std::move(hall));
    return id;
}
bool Museum::RegisterExhibit(const std::shared_ptr<BaseExhibit>& exhibit) {
    if (!exhibit || exhibit->museumId_ != 0 || exhibit->GetStatus() != ExhibitStatus::Created)
        throw MuseumException("Регистрация невозможна: экспонат уже принадлежит музею или не создан.");
    exhibits_.push_back(exhibit);
    exhibit->museumId_ = id_;
    return true;
}
std::shared_ptr<BaseExhibit> Museum::FindExhibit(int id) const {
    auto it = std::find_if(exhibits_.begin(), exhibits_.end(), [id](const auto& exhibit) {
        return exhibit->GetId() == id;
    });
    return it == exhibits_.end() ? nullptr : *it;
}
std::shared_ptr<BaseExhibit> Museum::FindExhibit(const std::string& title) const {
    auto it = std::find_if(exhibits_.begin(), exhibits_.end(), [&title](const auto& exhibit) {
        return exhibit->GetTitle() == title;
    });
    return it == exhibits_.end() ? nullptr : *it;
}
std::shared_ptr<BaseExhibit> Museum::Search(const ExhibitQuery& query) const {
    return std::visit([this](const auto& key) { return FindExhibit(key); }, query);
}
std::array<std::size_t, 3> Museum::GetStatusCounts() const {
    std::array<std::size_t, 3> counts{};
    for (const auto& exhibit : exhibits_)
        ++counts[static_cast<std::size_t>(exhibit->GetStatus())];
    return counts;
}
std::vector<std::shared_ptr<BaseExhibit>> Museum::GetCatalog() const {
    std::vector<std::shared_ptr<BaseExhibit>> result;
    std::copy(exhibits_.begin(), exhibits_.end(), std::back_inserter(result));
    return result;
}
Hall* Museum::FindHall(int id) const {
    auto it = halls_.find(id);
    return it == halls_.end() ? nullptr : it->second.get();
}
Hall* Museum::FindPlacement(int exhibitId) const {
    auto it = std::find_if(halls_.begin(), halls_.end(), [exhibitId](const auto& pair) {
        return pair.second->ContainsExhibit(exhibitId);
    });
    return it == halls_.end() ? nullptr : it->second.get();
}
bool Museum::PlaceExhibit(int exhibitId, int hallId) {
    const auto exhibit = FindExhibit(exhibitId);
    auto hall = FindHall(hallId);
    if (!exhibit || !hall || FindPlacement(exhibitId) || exhibit->GetStatus() != ExhibitStatus::Created)
        throw MuseumException("Размещение невозможно: проверьте музей, зал, состояние и текущее размещение.");
    hall->AddExhibit(exhibit);
    return true;
}
bool Museum::MoveExhibit(int exhibitId, int hallId) {
    const auto exhibit = FindExhibit(exhibitId);
    auto current = FindPlacement(exhibitId);
    auto target = FindHall(hallId);
    if (!exhibit || !current || !target || current == target)
        throw MuseumException("Перемещение невозможно: проверьте текущий и целевой зал.");
    target->AddExhibit(exhibit);
    current->RemoveExhibit(exhibitId);
    return true;
}
bool Museum::DisplayExhibit(int exhibitId) {
    const auto exhibit = FindExhibit(exhibitId);
    if (!exhibit || !FindPlacement(exhibitId)) throw MuseumException("Выставление требует размещения в музее.");
    return exhibit->Display();
}
bool Museum::ArchiveExhibit(int exhibitId) {
    const auto exhibit = FindExhibit(exhibitId);
    auto hall = FindPlacement(exhibitId);
    if (!exhibit || !hall) throw MuseumException("Архивирование требует размещённого экспоната.");
    if (std::any_of(routes_.begin(), routes_.end(), [exhibitId](const auto& route) {
        return route->GetStatus() == RouteStatus::Published && route->ContainsExhibit(exhibitId);
    })) throw MuseumException("Экспонат входит в опубликованный маршрут.");
    exhibit->Archive();
    hall->RemoveExhibit(exhibitId);
    return true;
}
void Museum::ShowHall(int hallId) const {
    if (const auto hall = FindHall(hallId)) {
        std::cout << "Зал: " << hall->GetName() << '\n';
        for (const auto& exhibit : hall->GetDisplayedExhibits())
            std::cout << exhibit->Describe() << '\n';
    } else throw MuseumException("Зал не принадлежит музею.");
}


const Hall& Museum::GetHall(int hallId) const {
    auto hall = FindHall(hallId);
    if (!hall) throw MuseumException("Зал не принадлежит музею.");
    return *hall;
}
std::optional<int> Museum::GetExhibitHall(int exhibitId) const {
    if (!FindExhibit(exhibitId)) throw MuseumException("Экспонат не принадлежит музею.");
    auto hall = FindPlacement(exhibitId);
    return hall ? std::optional<int>(hall->GetId()) : std::nullopt;
}
TourRoute& Museum::GetRoute(int routeId) const {
    auto it = std::find_if(routes_.begin(), routes_.end(), [routeId](const auto& route) {
        return route->GetId() == routeId;
    });
    if (it == routes_.end()) throw MuseumException("Маршрут не принадлежит музею.");
    return **it;
}
Visitor& Museum::GetVisitor(int visitorId) const {
    auto it = std::find_if(visitors_.begin(), visitors_.end(), [visitorId](const auto& visitor) {
        return visitor->GetId() == visitorId;
    });
    if (it == visitors_.end()) throw MuseumException("Посетитель не принадлежит музею.");
    return **it;
}
int Museum::CreateRoute(std::string name, std::string description) {
    auto route = std::make_unique<TourRoute>(std::move(name), std::move(description));
    int id = route->GetId(); routes_.push_back(std::move(route)); return id;
}
bool Museum::AddRouteExhibit(int routeId, int exhibitId) {
    GetRoute(routeId).AddExhibit(FindExhibit(exhibitId)); return true;
}
bool Museum::PublishRoute(int routeId) { GetRoute(routeId).Publish(); return true; }
bool Museum::ArchiveRoute(int routeId) {
    auto& route = GetRoute(routeId);
    if (std::any_of(visitors_.begin(), visitors_.end(), [routeId](const auto& visitor) {
        auto visit = dynamic_cast<const GuidedVisit*>(visitor->GetActiveVisit());
        return visit && visit->GetRouteId() == routeId;
    })) throw MuseumException("На маршруте активная экскурсия.");
    route.Archive(); return true;
}
int Museum::RegisterVisitor(std::string name) {
    auto visitor = std::make_unique<Visitor>(std::move(name));
    int id = visitor->GetId(); visitors_.push_back(std::move(visitor)); return id;
}
FreeVisit& Museum::StartFreeVisit(int visitorId) { return GetVisitor(visitorId).StartFreeVisit(*this); }
GuidedVisit& Museum::StartGuidedVisit(int visitorId, int routeId) {
    if (GetRoute(routeId).GetStatus() != RouteStatus::Published) throw MuseumException("Маршрут не опубликован.");
    return GetVisitor(visitorId).StartGuidedVisit(*this, routeId);
}

std::vector<const Hall*> Museum::GetHalls() const {
    std::vector<const Hall*> result;
    for (const auto& item : halls_) result.push_back(item.second.get());
    return result;
}

std::vector<const TourRoute*> Museum::GetRoutes() const {
    std::vector<const TourRoute*> result;
    for (const auto& item : routes_) result.push_back(item.get());
    return result;
}

std::vector<const Visitor*> Museum::GetVisitors() const {
    std::vector<const Visitor*> result;
    for (const auto& item : visitors_) result.push_back(item.get());
    return result;
}
