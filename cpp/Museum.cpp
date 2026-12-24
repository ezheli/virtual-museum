#include "Museum.hpp"
#include "MuseumException.hpp"
#include <iostream>
#include <utility>

int Museum::lastId_ = 0;
Museum::Museum(std::string name, std::string description)
    : id_(++lastId_), name_(std::move(name)), description_(std::move(description)) {
    std::cout << "Museum: " << name_ << '\n';
}
Museum::~Museum() noexcept {
    for (const auto& exhibit : exhibits_) {
        if (exhibit->IsAvailable()) exhibit->status_ = ExhibitStatus::Archived;
        exhibit->museumId_ = 0;
    }
    std::cout << "~Museum: " << name_ << '\n';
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
    halls_.push_back(std::move(hall));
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
    for (const auto& exhibit : exhibits_)
        if (exhibit->GetId() == id) return exhibit;
    return {};
}
std::shared_ptr<BaseExhibit> Museum::FindExhibit(const std::string& title) const {
    for (const auto& exhibit : exhibits_)
        if (exhibit->GetTitle() == title) return exhibit;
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
        throw MuseumException("Размещение невозможно: проверьте музей, зал, состояние и текущее размещение.");
    halls_[*hall]->AddExhibit(exhibit);
    return true;
}
bool Museum::MoveExhibit(int exhibitId, int hallId) {
    const auto exhibit = FindExhibit(exhibitId);
    auto current = FindPlacement(exhibitId);
    auto target = FindHall(hallId);
    if (!exhibit || !current || !target || current == target)
        throw MuseumException("Перемещение невозможно: проверьте текущий и целевой зал.");
    halls_[*target]->AddExhibit(exhibit);
    halls_[*current]->RemoveExhibit(exhibitId);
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
    for (const auto& route : routes_)
        if (route->GetStatus() == RouteStatus::Published && route->ContainsExhibit(exhibitId))
            throw MuseumException("Экспонат входит в опубликованный маршрут.");
    exhibit->Archive();
    halls_[*hall]->RemoveExhibit(exhibitId);
    return true;
}
void Museum::ShowHall(int hallId) const {
    if (const auto hall = FindHall(hallId)) {
        std::cout << "Зал: " << halls_[*hall]->GetName() << '\n';
        for (const auto& exhibit : halls_[*hall]->GetDisplayedExhibits())
            std::cout << exhibit->Describe() << '\n';
    } else throw MuseumException("Зал не принадлежит музею.");
}


const Hall& Museum::GetHall(int hallId) const {
    auto hall = FindHall(hallId);
    if (!hall) throw MuseumException("Зал не принадлежит музею.");
    return *halls_[*hall];
}
std::optional<int> Museum::GetExhibitHall(int exhibitId) const {
    if (!FindExhibit(exhibitId)) throw MuseumException("Экспонат не принадлежит музею.");
    auto hall = FindPlacement(exhibitId);
    return hall ? std::optional<int>(halls_[*hall]->GetId()) : std::nullopt;
}
TourRoute& Museum::GetRoute(int routeId) const {
    for (const auto& route : routes_) if (route->GetId() == routeId) return *route;
    throw MuseumException("Маршрут не принадлежит музею.");
}
Visitor& Museum::GetVisitor(int visitorId) const {
    for (const auto& visitor : visitors_) if (visitor->GetId() == visitorId) return *visitor;
    throw MuseumException("Посетитель не принадлежит музею.");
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
    for (const auto& visitor : visitors_) {
        auto visit = dynamic_cast<const GuidedVisit*>(visitor->GetActiveVisit());
        if (visit && visit->GetRouteId() == routeId) throw MuseumException("На маршруте активная экскурсия.");
    }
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
