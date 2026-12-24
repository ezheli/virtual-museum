#pragma once
#include "BaseExhibit.hpp"
#include <vector>

class Museum;
class Hall {
    friend class Museum;
    static int lastId_;
    int id_;
    std::string name_, description_;
    std::vector<std::weak_ptr<BaseExhibit>> exhibits_;
    void AddExhibit(const std::shared_ptr<BaseExhibit>& exhibit);
    void RemoveExhibit(int id);
public:
    Hall(std::string name, std::string description);
    Hall(const Hall&) = delete;
    Hall& operator=(const Hall&) = delete;
    ~Hall() noexcept;
    const std::string& GetDescription() const { return description_; }
    int GetId() const;
    const std::string& GetName() const;
    bool ContainsExhibit(int id) const;
    std::vector<std::shared_ptr<BaseExhibit>> GetExhibits() const;
    std::vector<std::shared_ptr<BaseExhibit>> GetDisplayedExhibits() const;
};

