#include "Diagnostics.hpp"
#include "BaseExhibit.hpp"
#include "MuseumException.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

int BaseExhibit::lastId_ = 0;
int BaseExhibit::GenerateId() { return ++lastId_; }

BaseExhibit::BaseExhibit()
    : BaseExhibit("Без названия", "", "Неизвестен", "Неизвестен", 60,
                  std::make_shared<ExhibitMaterial>("material", "Описание")) {
    if (traceLifetime) std::cout << "BaseExhibit: конструктор по умолчанию\n";
}

BaseExhibit::BaseExhibit(std::string title, std::string description, std::string author,
                         std::string creationPeriod, int duration,
                         std::shared_ptr<ExhibitMaterial> material)
    : id_(GenerateId()), data_(std::make_shared<Data>(Data{std::move(title), std::move(description), std::move(author),
        std::move(creationPeriod), ViewingDuration(duration),
        std::move(material)})) {
    if (!data_->material) throw MuseumException("Материал не задан.");
    if (traceLifetime) std::cout << "BaseExhibit: конструктор с параметрами #" << id_ << '\n';
}
BaseExhibit::Data BaseExhibit::CopyData(const Data& data) {
    return {data.title, data.description, data.author, data.creationPeriod,
            data.recommendedDuration, data.material->Clone()};
}
BaseExhibit::BaseExhibit(const BaseExhibit& other)
    : id_(GenerateId()), data_(std::make_shared<Data>(CopyData(*other.data_))) {
    if (traceLifetime) std::cout << "BaseExhibit: копирование #" << other.id_ << " -> #" << id_ << '\n';
}
BaseExhibit::BaseExhibit(BaseExhibit&& other) noexcept
    : id_(GenerateId()), data_(other.data_) {
    if (traceLifetime) std::cout << "BaseExhibit: перемещение #" << other.id_ << " -> #" << id_ << '\n';
}
BaseExhibit& BaseExhibit::operator=(const BaseExhibit& other) {
    if (this != &other) data_ = std::make_shared<Data>(CopyData(*other.data_));
    return *this;
}
BaseExhibit& BaseExhibit::operator=(BaseExhibit&& other) noexcept {
    if (this != &other) data_ = other.data_;
    return *this;
}
BaseExhibit::~BaseExhibit() noexcept { if (traceLifetime) std::cout << "~BaseExhibit #" << id_ << '\n'; }
void BaseExhibit::ShareMaterialWith(const BaseExhibit& other) { data_->material = other.data_->material; }
int BaseExhibit::GetId() const { return id_; }
const std::string& BaseExhibit::GetTitle() const { return data_->title; }
int BaseExhibit::GetRecommendedDuration() const { return data_->recommendedDuration.GetSeconds(); }
ExhibitStatus BaseExhibit::GetStatus() const { return status_; }
const std::string& BaseExhibit::GetCaption() const { return data_->material->GetCaption(); }
void BaseExhibit::UpdateCaption(const std::string& caption) {
    // Moved objects share data until a mutation. Explicit shallow clones share only material.
    if (data_.use_count() > 1) data_ = std::make_shared<Data>(CopyData(*data_));
    data_->material->UpdateCaption(caption);
}
bool BaseExhibit::Display() {
    if (status_ != ExhibitStatus::Created) throw MuseumException("Экспонат уже выставлен или архивирован.");
    status_ = ExhibitStatus::Displayed;
    return true;
}
bool BaseExhibit::Archive() {
    if (status_ != ExhibitStatus::Displayed) throw MuseumException("Архивировать можно только выставленный экспонат.");
    status_ = ExhibitStatus::Archived;
    return true;
}
bool BaseExhibit::IsAvailable() const noexcept { return status_ == ExhibitStatus::Displayed; }
bool BaseExhibit::Present() const {
    if (!IsAvailable()) throw MuseumException("Экспонат недоступен для просмотра.");
    PresentMaterial();
    return true;
}
std::string BaseExhibit::DescribeCommon() const {
    return "#" + std::to_string(id_) + " " + data_->title + " / " + data_->author
        + " (" + data_->creationPeriod + "); " + data_->description
        + "; " + std::to_string(GetRecommendedDuration()) + " сек.";
}
std::string BaseExhibit::Describe() const { return DescribeCommon(); }



std::ostream& operator<<(std::ostream& out, const BaseExhibit& exhibit) {
    return out << exhibit.Describe();
}
