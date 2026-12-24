#include "Diagnostics.hpp"
#include "ImageExhibit.hpp"
#include "MuseumException.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

ImageExhibit::ImageExhibit() : BaseExhibit(), width_(100), height_(100), maxZoom_(200) {
    if (traceLifetime) std::cout << "ImageExhibit: конструктор по умолчанию\n";
}
ImageExhibit::ImageExhibit(std::string title, std::string description, std::string author,
                           std::string period, int duration, std::shared_ptr<ExhibitMaterial> material,
                           int width, int height, int maxZoom)
    : BaseExhibit(std::move(title), std::move(description), std::move(author),
                  std::move(period), duration, std::move(material)),
      width_(width), height_(height), maxZoom_(maxZoom) {
    if (width <= 0 || height <= 0 || maxZoom < 100)
        throw MuseumException("Недопустимые размеры или максимальный масштаб изображения.");
    if (traceLifetime) std::cout << "ImageExhibit: конструктор с параметрами\n";
}
ImageExhibit::ImageExhibit(const ImageExhibit& other)
    : BaseExhibit(other), width_(other.width_), height_(other.height_), maxZoom_(other.maxZoom_) {
    if (traceLifetime) std::cout << "ImageExhibit: копирование\n";
}
ImageExhibit::ImageExhibit(ImageExhibit&& other) noexcept
    : BaseExhibit(std::move(other)), width_(other.width_), height_(other.height_), maxZoom_(other.maxZoom_) {
    if (traceLifetime) std::cout << "ImageExhibit: перемещение\n";
}
ImageExhibit::~ImageExhibit() noexcept { if (traceLifetime) std::cout << "~ImageExhibit\n"; }
std::string ImageExhibit::Describe() const {
    return BaseExhibit::Describe() + "; изображение " + std::to_string(width_) + "x" + std::to_string(height_) + ", до " + std::to_string(maxZoom_) + "%";
}
void ImageExhibit::Preview() const {
    if (!IsAvailable()) throw MuseumException("Предпросмотр недоступен.");
    std::cout << "Предпросмотр изображения: " << GetTitle() << '\n';
}
void ImageExhibit::PresentMaterial() const {
    std::cout << "Изображение: " << GetTitle() << " / " << GetCaption() << '\n';
}
bool ImageExhibit::Zoom(int percent) const {
    if (!IsAvailable() || percent < 100 || percent > maxZoom_)
        throw MuseumException("Недоступный экспонат или недопустимый масштаб.");
    std::cout << "Увеличение: " << percent << "%\n";
    return true;
}
std::unique_ptr<BaseExhibit> ImageExhibit::Clone() const { return std::make_unique<ImageExhibit>(*this); }
std::unique_ptr<BaseExhibit> ImageExhibit::ShallowClone() const {
    auto copy = std::make_unique<ImageExhibit>(*this);
    copy->ShareMaterialWith(*this);
    return copy;
}

