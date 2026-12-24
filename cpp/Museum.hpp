#pragma once

#include "Hall.hpp"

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
    const Hall& GetHall() const;
    bool RegisterExhibit(Exhibit& exhibit);
    bool PlaceExhibit(Exhibit& exhibit);
    bool DisplayExhibit(Exhibit& exhibit);
    bool ArchiveExhibit(Exhibit& exhibit);
    void ShowCatalog() const;

private:
    friend class Exhibit;

    static int GenerateId();
    bool CheckMembership(const Exhibit& exhibit) const;
    void UnregisterExhibit(Exhibit& exhibit);

    int id_;
    std::string name_;
    std::string description_;
    Hall hall_;
    std::vector<Exhibit*> exhibits_;
};
