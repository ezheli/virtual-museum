#pragma once
#include "ExhibitMaterial.hpp"
#include "ViewingDuration.hpp"
#include <memory>
#include <string>

enum class ExhibitStatus { Created, Displayed, Archived };
class Museum;

class BaseExhibit {
    friend class Museum;
    struct Data {
        std::string title, description, author, creationPeriod;
        ViewingDuration recommendedDuration;
        std::shared_ptr<ExhibitMaterial> material;
    };
    static int lastId_;
    const int id_;
    int museumId_ = 0;
    ExhibitStatus status_ = ExhibitStatus::Created;
    Data data_;
    static Data CopyData(const Data& data);
    static Data MoveData(BaseExhibit& source);
    bool Display();
    bool Archive();
protected:
    BaseExhibit();
    BaseExhibit(std::string title, std::string description, std::string author,
                std::string creationPeriod, int duration, std::shared_ptr<ExhibitMaterial> material);
    BaseExhibit(const BaseExhibit& other);
    BaseExhibit(BaseExhibit&& other);
    BaseExhibit& operator=(const BaseExhibit& other);
    BaseExhibit& operator=(BaseExhibit&& other);
    void ShareMaterialWith(const BaseExhibit& other);
    std::string DescribeCommon() const;
    virtual void PresentMaterial() const = 0;
public:
    virtual ~BaseExhibit();
    static int GenerateId();
    int GetId() const;
    const std::string& GetTitle() const;
    int GetRecommendedDuration() const;
    ExhibitStatus GetStatus() const;
    const std::string& GetCaption() const;
    void UpdateCaption(const std::string& caption);
    bool IsAvailable() const;
    bool Present() const;
    bool View() const { return Present(); }
    virtual std::string Describe() const;
    virtual std::unique_ptr<BaseExhibit> Clone() const = 0;
    virtual std::unique_ptr<BaseExhibit> ShallowClone() const = 0;
};

