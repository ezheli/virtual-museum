#include "Visit.hpp"
#include "Museum.hpp"
#include "MuseumException.hpp"
#include <algorithm>
#include <utility>

int TourRoute::lastId_ = 0;
int BaseVisit::lastId_ = 0;
int Visitor::lastId_ = 0;

TourRoute::TourRoute(std::string name, std::string description)
    : name_(std::move(name)), description_(std::move(description)) {}
void TourRoute::RequireDraft() const {
    if (status_ != RouteStatus::Draft) throw MuseumException("Редактировать можно только черновик.");
}
bool TourRoute::ContainsExhibit(int id) const {
    for (const auto& weak : exhibits_)
        if (auto exhibit = weak.lock(); exhibit && exhibit->GetId() == id) return true;
    return false;
}
void TourRoute::AddExhibit(const std::shared_ptr<BaseExhibit>& exhibit) {
    RequireDraft();
    if (!exhibit || ContainsExhibit(exhibit->GetId())) throw MuseumException("Экспонат отсутствует или уже в маршруте.");
    exhibits_.push_back(exhibit);
}
void TourRoute::RemoveExhibit(int id) {
    RequireDraft();
    auto it = std::find_if(exhibits_.begin(), exhibits_.end(), [id](const auto& weak) {
        auto exhibit = weak.lock();
        return exhibit && exhibit->GetId() == id;
    });
    if (it == exhibits_.end()) throw MuseumException("Экспонат отсутствует в маршруте.");
    exhibits_.erase(it);
}
void TourRoute::MoveExhibit(int id, std::size_t position) {
    RequireDraft();
    if (position >= exhibits_.size() || !ContainsExhibit(id)) throw MuseumException("Неверная позиция или экспонат.");
    auto it = std::find_if(exhibits_.begin(), exhibits_.end(), [id](const auto& weak) {
        auto exhibit = weak.lock();
        return exhibit && exhibit->GetId() == id;
    });
    auto entry = *it;
    exhibits_.erase(it);
    exhibits_.insert(exhibits_.begin() + static_cast<std::ptrdiff_t>(position), entry);
}
std::shared_ptr<BaseExhibit> TourRoute::GetExhibitAt(std::size_t position) const {
    if (position >= exhibits_.size()) throw MuseumException("Позиция вне маршрута.");
    auto exhibit = exhibits_[position].lock();
    if (!exhibit) throw MuseumException("Экспонат маршрута недоступен.");
    return exhibit;
}
int TourRoute::GetEstimatedDuration() const {
    ViewingDuration total;
    for (std::size_t i = 0; i < exhibits_.size(); ++i)
        total += ViewingDuration(GetExhibitAt(i)->GetRecommendedDuration());
    return total.GetSeconds();
}
void TourRoute::Publish() {
    RequireDraft();
    if (exhibits_.empty()) throw MuseumException("Пустой маршрут.");
    for (std::size_t i = 0; i < exhibits_.size(); ++i)
        if (!GetExhibitAt(i)->IsAvailable()) throw MuseumException("Маршрут содержит невыставленный экспонат.");
    status_ = RouteStatus::Published;
}
void TourRoute::Archive() {
    if (status_ != RouteStatus::Published) throw MuseumException("Архивировать можно опубликованный маршрут.");
    status_ = RouteStatus::Archived;
}

std::shared_ptr<BaseExhibit> ShortestFirst::Recommend(const std::vector<std::shared_ptr<BaseExhibit>>& exhibits) const {
    std::shared_ptr<BaseExhibit> best;
    for (const auto& exhibit : exhibits)
        if (!best || exhibit->GetRecommendedDuration() < best->GetRecommendedDuration() ||
            (exhibit->GetRecommendedDuration() == best->GetRecommendedDuration() && exhibit->GetId() < best->GetId()))
            best = exhibit;
    return best;
}
std::shared_ptr<BaseExhibit> AlphabeticalOrder::Recommend(const std::vector<std::shared_ptr<BaseExhibit>>& exhibits) const {
    std::shared_ptr<BaseExhibit> best;
    for (const auto& exhibit : exhibits)
        if (!best || exhibit->GetTitle() < best->GetTitle() ||
            (exhibit->GetTitle() == best->GetTitle() && exhibit->GetId() < best->GetId()))
            best = exhibit;
    return best;
}
BaseVisit::BaseVisit(Museum& museum, int visitorId) : visitorId_(visitorId), museum_(museum) {}
void BaseVisit::Start() noexcept { startTime_ = std::chrono::steady_clock::now(); status_ = VisitStatus::Active; }
void BaseVisit::RequireActive() const {
    if (!IsActive()) throw MuseumException("Посещение не активно.");
}
bool BaseVisit::ViewExhibit(int exhibitId) {
    RequireActive();
    CheckView(exhibitId);
    auto exhibit = museum_.FindExhibit(exhibitId);
    if (!exhibit) throw MuseumException("Экспонат не принадлежит музею.");
    exhibit->Present();
    viewedExhibitIds_.push_back(exhibitId);
    return true;
}
bool BaseVisit::Finish() {
    RequireActive(); CheckFinish();
    endTime_ = std::chrono::steady_clock::now(); status_ = VisitStatus::Completed;
    return true;
}
bool BaseVisit::Cancel() {
    RequireActive();
    endTime_ = std::chrono::steady_clock::now(); status_ = VisitStatus::Cancelled;
    return true;
}
long long BaseVisit::GetDuration() const noexcept {
    if (status_ == VisitStatus::Created) return 0;
    auto end = IsActive() ? std::chrono::steady_clock::now() : endTime_;
    return std::chrono::duration_cast<std::chrono::seconds>(end - startTime_).count();
}
FreeVisit::FreeVisit(Museum& museum, int visitorId)
    : BaseVisit(museum, visitorId), recommendationPolicy_(std::make_unique<ShortestFirst>()) {}
bool FreeVisit::EnterHall(int hallId) {
    RequireActive();
    GetMuseum().GetHall(hallId);
    currentHallId_ = hallId;
    return true;
}
std::vector<std::shared_ptr<BaseExhibit>> FreeVisit::GetAvailableExhibits() const {
    RequireActive();
    if (!currentHallId_) return {};
    return GetMuseum().GetHall(*currentHallId_).GetDisplayedExhibits();
}
void FreeVisit::CheckView(int exhibitId) const {
    if (!currentHallId_ || !GetMuseum().GetHall(*currentHallId_).ContainsExhibit(exhibitId))
        throw MuseumException("Экспонат вне текущего зала.");
}
std::shared_ptr<BaseExhibit> FreeVisit::GetRecommendedExhibit() const {
    std::vector<std::shared_ptr<BaseExhibit>> candidates;
    for (const auto& exhibit : GetAvailableExhibits()) {
        const auto& viewed = GetViewedExhibits();
        if (std::find(viewed.begin(), viewed.end(), exhibit->GetId()) == viewed.end()) candidates.push_back(exhibit);
    }
    return recommendationPolicy_->Recommend(candidates);
}
bool FreeVisit::SetRecommendationPolicy(std::unique_ptr<IRecommendationPolicy> policy) {
    RequireActive();
    if (!policy) throw MuseumException("Стратегия не задана.");
    recommendationPolicy_ = std::move(policy);
    return true;
}
GuidedVisit::GuidedVisit(Museum& museum, int visitorId, int routeId)
    : BaseVisit(museum, visitorId), routeId_(routeId) {}
std::shared_ptr<BaseExhibit> GuidedVisit::GetCurrentExhibit() const {
    RequireActive();
    const auto& route = GetMuseum().GetRoute(routeId_);
    if (GetProgress() == route.GetExhibitCount()) return {};
    return route.GetExhibitAt(GetProgress());
}
std::optional<int> GuidedVisit::GetCurrentHall() const {
    auto exhibit = GetCurrentExhibit();
    return exhibit ? GetMuseum().GetExhibitHall(exhibit->GetId()) : std::nullopt;
}
void GuidedVisit::CheckView(int exhibitId) const {
    auto current = GetCurrentExhibit();
    if (!current || current->GetId() != exhibitId) throw MuseumException("Нарушен порядок экскурсии.");
}
void GuidedVisit::CheckFinish() const {
    if (GetProgress() != GetMuseum().GetRoute(routeId_).GetExhibitCount())
        throw MuseumException("Маршрут ещё не пройден.");
}
Visitor::Visitor(std::string name) : name_(std::move(name)) {}
const BaseVisit* Visitor::GetActiveVisit() const noexcept {
    if (!visits_.empty() && visits_.back()->IsActive()) return visits_.back().get();
    return nullptr;
}
std::vector<const BaseVisit*> Visitor::GetVisitHistory() const {
    std::vector<const BaseVisit*> history;
    for (const auto& visit : visits_) history.push_back(visit.get());
    return history;
}
FreeVisit& Visitor::StartFreeVisit(Museum& museum) {
    if (HasActiveVisit()) throw MuseumException("У посетителя уже есть активное посещение.");
    auto visit = std::make_unique<FreeVisit>(museum, id_);
    auto& result = *visit;
    visits_.push_back(std::move(visit)); result.Start();
    return result;
}
GuidedVisit& Visitor::StartGuidedVisit(Museum& museum, int routeId) {
    if (HasActiveVisit()) throw MuseumException("У посетителя уже есть активное посещение.");
    auto visit = std::make_unique<GuidedVisit>(museum, id_, routeId);
    auto& result = *visit;
    visits_.push_back(std::move(visit)); result.Start();
    return result;
}
