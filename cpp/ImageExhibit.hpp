#pragma once
#include "BaseExhibit.hpp"
#include "IPreviewable.hpp"

class ImageExhibit final : public BaseExhibit, public IPreviewable {
    int width_, height_, maxZoom_;
public:
    ImageExhibit();
    ImageExhibit(std::string title, std::string description, std::string author,
                 std::string period, int duration, std::shared_ptr<ExhibitMaterial> material,
                 int width, int height, int maxZoom);
    ImageExhibit(const ImageExhibit& other);
    ImageExhibit(ImageExhibit&& other) noexcept;
    ImageExhibit& operator=(const ImageExhibit&) = default;
    ImageExhibit& operator=(ImageExhibit&&) noexcept = default;
    ~ImageExhibit() noexcept override;
    std::string TypeLabel() const { return "ImageExhibit"; }
    void Preview() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseExhibit> Clone() const override;
    std::unique_ptr<BaseExhibit> ShallowClone() const override;
    bool Zoom(int percent) const;
protected:
    void PresentMaterial() const override;
};

