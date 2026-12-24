#pragma once

#include <memory>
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
    std::string GetName() const;
    bool ContainsExhibit(const std::shared_ptr<Exhibit>& exhibit) const;
    void ShowExhibits() const;

private:
    friend class Museum;

    Hall(std::string name, std::string description);
    static int GenerateId();
    bool AddExhibit(const std::shared_ptr<Exhibit>& exhibit);
    bool RemoveExhibit(const std::shared_ptr<Exhibit>& exhibit);

    int id_;
    std::string name_;
    std::string description_;
    std::vector<std::weak_ptr<Exhibit>> exhibits_;
};
