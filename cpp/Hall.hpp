#pragma once

#include <string>
#include <vector>

class Exhibit;
class Museum;

class Hall
{
public:
    ~Hall();
    Hall(const Hall&) = delete;
    Hall& operator=(const Hall&) = delete;

    int GetId() const;
    const std::string& GetName() const;
    bool ContainsExhibit(const Exhibit& exhibit) const;
    void ShowExhibits() const;

private:
    friend class Museum;
    friend class Exhibit;

    Hall(std::string name, std::string description);
    static int GenerateId();
    bool AddExhibit(Exhibit& exhibit);
    bool RemoveExhibit(Exhibit& exhibit);
    void DetachExhibit(Exhibit& exhibit);

    int id_;
    std::string name_;
    std::string description_;
    std::vector<Exhibit*> exhibits_;
};
