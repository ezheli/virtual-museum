#pragma once
#include "BaseExhibit.hpp"

class ImageExhibit final : public BaseExhibit {
    int width_, height_, maxZoom_;
public:
    ImageExhibit();
    ImageExhibit(std::string title, std::string description, std::string author,
                 std::string period, int duration, std::shared_ptr<ExhibitMaterial> material,
                 int width, int height, int maxZoom);
    ImageExhibit(const ImageExhibit& other);
    ImageExhibit(ImageExhibit&& other);
    ImageExhibit& operator=(const ImageExhibit&) = default;
    ImageExhibit& operator=(ImageExhibit&&) = default;
    ~ImageExhibit() override;
    std::string Describe() const override;
    std::unique_ptr<BaseExhibit> Clone() const override;
    std::unique_ptr<BaseExhibit> ShallowClone() const override;
    bool Zoom(int percent) const;
protected:
    void PresentMaterial() const override;
};

