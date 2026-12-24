#pragma once
#include "BaseExhibit.hpp"
#include <chrono>
#include <optional>
#include <vector>
#include <list>

class Museum;
enum class RouteStatus { Draft, Published, Archived };
enum class VisitStatus { Created, Active, Completed, Cancelled };

class TourRoute {
    friend class Museum;
    static int lastId_;
    int id_ = ++lastId_;
    std::string name_, description_;
    std::list<std::weak_ptr<BaseExhibit>> exhibits_;
    RouteStatus status_ = RouteStatus::Draft;
    void RequireDraft() const;
    void AddExhibit(const std::shared_ptr<BaseExhibit>& exhibit);
    void Publish();
    void Archive();
public:
    TourRoute(std::string name, std::string description);
    TourRoute(const TourRoute&) = delete;
    TourRoute& operator=(const TourRoute&) = delete;
    int GetId() const noexcept { return id_; }
    const std::string& GetName() const { return name_; }
    const std::string& GetDescription() const { return description_; }
    RouteStatus GetStatus() const noexcept { return status_; }
    bool ContainsExhibit(int id) const;
    void RemoveExhibit(int id);
    void MoveExhibit(int id, std::size_t position);
    std::shared_ptr<BaseExhibit> GetExhibitAt(std::size_t position) const;
    std::size_t GetExhibitCount() const noexcept { return exhibits_.size(); }
    int GetEstimatedDuration() const;
};

class IRecommendationPolicy {
public:
    virtual ~IRecommendationPolicy() noexcept = default;
    virtual std::shared_ptr<BaseExhibit> Recommend(
        const std::vector<std::shared_ptr<BaseExhibit>>& exhibits) const = 0;
};
class ShortestFirst final : public IRecommendationPolicy {
public:
    std::shared_ptr<BaseExhibit> Recommend(const std::vector<std::shared_ptr<BaseExhibit>>& exhibits) const override;
};
class AlphabeticalOrder final : public IRecommendationPolicy {
public:
    std::shared_ptr<BaseExhibit> Recommend(const std::vector<std::shared_ptr<BaseExhibit>>& exhibits) const override;
};

class BaseVisit {
    friend class Visitor;
    static int lastId_;
    int id_ = ++lastId_, visitorId_;
    Museum& museum_;
    VisitStatus status_ = VisitStatus::Created;
    std::chrono::steady_clock::time_point startTime_, endTime_;
    std::vector<int> viewedExhibitIds_;
    void Start() noexcept;
protected:
    BaseVisit(Museum& museum, int visitorId);
    Museum& GetMuseum() const noexcept { return museum_; }
    void RequireActive() const;
    virtual void CheckView(int exhibitId) const = 0;
    virtual void CheckFinish() const = 0;
public:
    BaseVisit(const BaseVisit&) = delete;
    BaseVisit& operator=(const BaseVisit&) = delete;
    virtual ~BaseVisit() noexcept = default;
    int GetId() const noexcept { return id_; }
    int GetVisitorId() const noexcept { return visitorId_; }
    VisitStatus GetStatus() const noexcept { return status_; }
    bool IsActive() const noexcept { return status_ == VisitStatus::Active; }
    const std::vector<int>& GetViewedExhibits() const noexcept { return viewedExhibitIds_; }
    bool ViewExhibit(int exhibitId);
    bool Finish();
    bool Cancel();
    long long GetDuration() const noexcept;
};

class FreeVisit final : public BaseVisit {
    std::optional<int> currentHallId_;
    std::unique_ptr<IRecommendationPolicy> recommendationPolicy_;
    void CheckView(int exhibitId) const override;
    void CheckFinish() const override {}
public:
    FreeVisit(Museum& museum, int visitorId);
    std::optional<int> GetCurrentHall() const { return currentHallId_; }
    std::shared_ptr<BaseExhibit> GetAvailableExhibit(int id) const;
    bool EnterHall(int hallId);
    std::vector<std::shared_ptr<BaseExhibit>> GetAvailableExhibits() const;
    std::shared_ptr<BaseExhibit> GetRecommendedExhibit() const;
    bool SetRecommendationPolicy(std::unique_ptr<IRecommendationPolicy> policy);
};

class GuidedVisit final : public BaseVisit {
    int routeId_;
    void CheckView(int exhibitId) const override;
    void CheckFinish() const override;
public:
    GuidedVisit(Museum& museum, int visitorId, int routeId);
    int GetRouteId() const noexcept { return routeId_; }
    std::size_t GetProgress() const noexcept { return GetViewedExhibits().size(); }
    std::shared_ptr<BaseExhibit> GetCurrentExhibit() const;
    std::optional<int> GetCurrentHall() const;
};

class Visitor {
    friend class Museum;
    static int lastId_;
    int id_ = ++lastId_;
    std::string name_;
    std::vector<std::unique_ptr<BaseVisit>> visits_;
    FreeVisit& StartFreeVisit(Museum& museum);
    GuidedVisit& StartGuidedVisit(Museum& museum, int routeId);
public:
    explicit Visitor(std::string name);
    Visitor(const Visitor&) = delete;
    Visitor& operator=(const Visitor&) = delete;
    int GetId() const noexcept { return id_; }
    const std::string& GetName() const { return name_; }
    BaseVisit* GetActiveVisit() noexcept {
        return HasActiveVisit() ? visits_.back().get() : nullptr;
    }
    const BaseVisit* GetActiveVisit() const noexcept;
    bool HasActiveVisit() const noexcept { return GetActiveVisit() != nullptr; }
    std::vector<const BaseVisit*> GetVisitHistory() const;
};
