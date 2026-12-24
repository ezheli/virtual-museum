#pragma once
#include "Hall.hpp"
#include <optional>

class Museum {
    static int lastId_;
    int id_;
    std::string name_, description_;
    std::vector<std::shared_ptr<BaseExhibit>> exhibits_;
    std::vector<std::unique_ptr<Hall>> halls_;
    std::optional<std::size_t> FindHall(int id) const;
    std::optional<std::size_t> FindPlacement(int exhibitId) const;
public:
    Museum(std::string name, std::string description);
    Museum(const Museum&) = delete;
    Museum& operator=(const Museum&) = delete;
    ~Museum();
    int GetId() const;
    void ShowCatalog() const;
    int AddHall(const std::string& name, const std::string& description);
    bool RegisterExhibit(const std::shared_ptr<BaseExhibit>& exhibit);
    std::shared_ptr<BaseExhibit> FindExhibit(int id) const;
    bool PlaceExhibit(int exhibitId, int hallId);
    bool MoveExhibit(int exhibitId, int hallId);
    bool DisplayExhibit(int exhibitId);
    bool ArchiveExhibit(int exhibitId);
    void ShowHall(int hallId) const;
};

