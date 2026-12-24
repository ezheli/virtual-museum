#pragma once
#include "Hall.hpp"
#include "Visit.hpp"
#include <optional>
#include <map>
#include <array>
#include <variant>

using ExhibitQuery = std::variant<int, std::string>;

class Museum {
    static int lastId_;
    int id_;
    std::string name_, description_;
    std::vector<std::shared_ptr<BaseExhibit>> exhibits_;
    std::map<int, std::unique_ptr<Hall>> halls_;
    std::vector<std::unique_ptr<TourRoute>> routes_;
    std::vector<std::unique_ptr<Visitor>> visitors_;
    Hall* FindHall(int id) const;
    Hall* FindPlacement(int exhibitId) const;
public:
    Museum(std::string name, std::string description);
    Museum(const Museum&) = delete;
    Museum& operator=(const Museum&) = delete;
    ~Museum() noexcept;
    int GetId() const;
    std::vector<const Hall*> GetHalls() const;
    std::vector<const TourRoute*> GetRoutes() const;
    std::vector<const Visitor*> GetVisitors() const;
    void ShowCatalog() const;
    int AddHall(const std::string& name, const std::string& description);
    bool RegisterExhibit(const std::shared_ptr<BaseExhibit>& exhibit);
    std::shared_ptr<BaseExhibit> FindExhibit(int id) const;
    std::shared_ptr<BaseExhibit> FindExhibit(const std::string& title) const;
    std::shared_ptr<BaseExhibit> Search(const ExhibitQuery& query) const;
    std::array<std::size_t, 3> GetStatusCounts() const;
    std::vector<std::shared_ptr<BaseExhibit>> GetCatalog() const;
    bool PlaceExhibit(int exhibitId, int hallId);
    bool MoveExhibit(int exhibitId, int hallId);
    bool DisplayExhibit(int exhibitId);
    bool ArchiveExhibit(int exhibitId);
    void ShowHall(int hallId) const;
    const Hall& GetHall(int hallId) const;
    std::optional<int> GetExhibitHall(int exhibitId) const;
    TourRoute& GetRoute(int routeId) const;
    Visitor& GetVisitor(int visitorId) const;
    int CreateRoute(std::string name, std::string description);
    bool AddRouteExhibit(int routeId, int exhibitId);
    bool PublishRoute(int routeId);
    bool ArchiveRoute(int routeId);
    int RegisterVisitor(std::string name);
    FreeVisit& StartFreeVisit(int visitorId);
    GuidedVisit& StartGuidedVisit(int visitorId, int routeId);
};

