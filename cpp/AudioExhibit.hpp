#pragma once
#include "BaseExhibit.hpp"

class AudioExhibit final : public BaseExhibit {
    int audioLength_;
    std::string narrator_;
public:
    AudioExhibit(std::string title, std::string description, std::string author,
                 std::string period, int duration, std::shared_ptr<ExhibitMaterial> material,
                 int audioLength, std::string narrator);
    AudioExhibit(const AudioExhibit& other);
    AudioExhibit(AudioExhibit&& other);
    AudioExhibit& operator=(const AudioExhibit&) = default;
    AudioExhibit& operator=(AudioExhibit&&) = default;
    ~AudioExhibit() override;
    std::string Describe() const override;
    std::unique_ptr<BaseExhibit> Clone() const override;
    std::unique_ptr<BaseExhibit> ShallowClone() const override;
    bool PlayFragment(int start, int end) const;
protected:
    void PresentMaterial() const override;
};

