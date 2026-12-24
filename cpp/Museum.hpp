#pragma once

#include "Hall.hpp"

#include <memory>
#include <string>
#include <vector>

class Exhibit;

class Museum
{
public:
    Museum(std::string name, std::string description,
           std::string hallName, std::string hallDescription);
    ~Museum();

    Museum(const Museum&) = delete;
    Museum& operator=(const Museum&) = delete;

    int GetId() const;
    void ShowHall() const;
    bool RegisterExhibit(const std::shared_ptr<Exhibit>& exhibit);
    bool PlaceExhibit(const std::shared_ptr<Exhibit>& exhibit);
    bool DisplayExhibit(const std::shared_ptr<Exhibit>& exhibit);
    bool ArchiveExhibit(const std::shared_ptr<Exhibit>& exhibit);
    void ShowCatalog() const;

private:
    static int GenerateId();
    bool CheckMembership(const std::shared_ptr<Exhibit>& exhibit) const;

    int id_;
    std::string name_;
    std::string description_;
    // Зал уничтожается раньше каталога, поэтому его наблюдатели ещё действительны.
    std::vector<std::shared_ptr<Exhibit>> exhibits_;
    Hall hall_;
};
