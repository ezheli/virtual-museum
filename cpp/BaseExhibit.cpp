#include "BaseExhibit.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

int BaseExhibit::lastId_ = 0;
int BaseExhibit::GenerateId() { return ++lastId_; }

BaseExhibit::BaseExhibit()
    : BaseExhibit("Без названия", "", "Неизвестен", "Неизвестен", 60,
                  std::make_shared<ExhibitMaterial>("material", "Описание")) {
    std::cout << "BaseExhibit: конструктор по умолчанию\n";
}

BaseExhibit::BaseExhibit(std::string title, std::string description, std::string author,
                         std::string creationPeriod, int duration,
                         std::shared_ptr<ExhibitMaterial> material)
    : id_(GenerateId()), data_{std::move(title), std::move(description), std::move(author),
        std::move(creationPeriod), ViewingDuration(duration),
        material ? std::move(material) : std::make_shared<ExhibitMaterial>("material", "")} {
    std::cout << "BaseExhibit: конструктор с параметрами #" << id_ << '\n';
}
BaseExhibit::Data BaseExhibit::CopyData(const Data& data) {
    return {data.title, data.description, data.author, data.creationPeriod,
            data.recommendedDuration, data.material->Clone()};
}
BaseExhibit::Data BaseExhibit::MoveData(BaseExhibit& source) {
    if (source.museumId_ != 0 || source.status_ != ExhibitStatus::Created)
        return CopyData(source.data_);
    Data replacement{"Без названия", "", "Неизвестен", "Неизвестен",
                     source.data_.recommendedDuration,
                     std::make_shared<ExhibitMaterial>("material", "")};
    return std::exchange(source.data_, std::move(replacement));
}
BaseExhibit::BaseExhibit(const BaseExhibit& other)
    : id_(GenerateId()), data_(CopyData(other.data_)) {
    std::cout << "BaseExhibit: копирование #" << other.id_ << " -> #" << id_ << '\n';
}
BaseExhibit::BaseExhibit(BaseExhibit&& other)
    : id_(GenerateId()), data_(MoveData(other)) {
    std::cout << "BaseExhibit: перемещение #" << other.id_ << " -> #" << id_ << '\n';
}
BaseExhibit& BaseExhibit::operator=(const BaseExhibit& other) {
    if (this != &other) data_ = CopyData(other.data_);
    return *this;
}
BaseExhibit& BaseExhibit::operator=(BaseExhibit&& other) {
    if (this != &other) data_ = MoveData(other);
    return *this;
}
BaseExhibit::~BaseExhibit() { std::cout << "~BaseExhibit #" << id_ << '\n'; }
void BaseExhibit::ShareMaterialWith(const BaseExhibit& other) { data_.material = other.data_.material; }
int BaseExhibit::GetId() const { return id_; }
const std::string& BaseExhibit::GetTitle() const { return data_.title; }
int BaseExhibit::GetRecommendedDuration() const { return data_.recommendedDuration.GetSeconds(); }
ExhibitStatus BaseExhibit::GetStatus() const { return status_; }
const std::string& BaseExhibit::GetCaption() const { return data_.material->GetCaption(); }
void BaseExhibit::UpdateCaption(const std::string& caption) { data_.material->UpdateCaption(caption); }
bool BaseExhibit::Display() {
    if (status_ != ExhibitStatus::Created) return false;
    status_ = ExhibitStatus::Displayed;
    return true;
}
bool BaseExhibit::Archive() {
    if (status_ != ExhibitStatus::Displayed) return false;
    status_ = ExhibitStatus::Archived;
    return true;
}
bool BaseExhibit::IsAvailable() const { return status_ == ExhibitStatus::Displayed; }
bool BaseExhibit::Present() const {
    if (!IsAvailable()) return false;
    PresentMaterial();
    return true;
}
std::string BaseExhibit::DescribeCommon() const {
    return "#" + std::to_string(id_) + " " + data_.title + " / " + data_.author
        + " (" + data_.creationPeriod + "); " + data_.description
        + "; " + std::to_string(GetRecommendedDuration()) + " сек.";
}
std::string BaseExhibit::Describe() const { return DescribeCommon(); }

