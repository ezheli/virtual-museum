#include "ImageExhibit.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

ImageExhibit::ImageExhibit() : BaseExhibit(), width_(100), height_(100), maxZoom_(200) {
    std::cout << "ImageExhibit: конструктор по умолчанию\n";
}
ImageExhibit::ImageExhibit(std::string title, std::string description, std::string author,
                           std::string period, int duration, std::shared_ptr<ExhibitMaterial> material,
                           int width, int height, int maxZoom)
    : BaseExhibit(std::move(title), std::move(description), std::move(author),
                  std::move(period), duration, std::move(material)),
      width_(std::max(1, width)), height_(std::max(1, height)), maxZoom_(std::max(100, maxZoom)) {
    std::cout << "ImageExhibit: конструктор с параметрами\n";
}
ImageExhibit::ImageExhibit(const ImageExhibit& other)
    : BaseExhibit(other), width_(other.width_), height_(other.height_), maxZoom_(other.maxZoom_) {
    std::cout << "ImageExhibit: копирование\n";
}
ImageExhibit::ImageExhibit(ImageExhibit&& other)
    : BaseExhibit(std::move(other)), width_(other.width_), height_(other.height_), maxZoom_(other.maxZoom_) {
    std::cout << "ImageExhibit: перемещение\n";
}
ImageExhibit::~ImageExhibit() { std::cout << "~ImageExhibit\n"; }
std::string ImageExhibit::Describe() const {
    return BaseExhibit::Describe() + "; изображение " + std::to_string(width_) + "x" + std::to_string(height_);
}
void ImageExhibit::PresentMaterial() const {
    std::cout << "Изображение: " << GetTitle() << " / " << GetCaption() << '\n';
}
bool ImageExhibit::Zoom(int percent) const {
    if (!IsAvailable() || percent < 100 || percent > maxZoom_) return false;
    std::cout << "Увеличение: " << percent << "%\n";
    return true;
}
std::unique_ptr<BaseExhibit> ImageExhibit::Clone() const { return std::make_unique<ImageExhibit>(*this); }
std::unique_ptr<BaseExhibit> ImageExhibit::ShallowClone() const {
    auto copy = std::make_unique<ImageExhibit>(*this);
    copy->ShareMaterialWith(*this);
    return copy;
}

