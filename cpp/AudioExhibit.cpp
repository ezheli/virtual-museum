#include "AudioExhibit.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

AudioExhibit::AudioExhibit(std::string title, std::string description, std::string author,
                           std::string period, int duration, std::shared_ptr<ExhibitMaterial> material,
                           int audioLength, std::string narrator)
    : BaseExhibit(std::move(title), std::move(description), std::move(author),
                  std::move(period), std::max({duration, audioLength, 1}), std::move(material)),
      audioLength_(std::max(1, audioLength)), narrator_(std::move(narrator)) {
    std::cout << "AudioExhibit: конструктор с параметрами\n";
}
AudioExhibit::AudioExhibit(const AudioExhibit& other)
    : BaseExhibit(other), audioLength_(other.audioLength_), narrator_(other.narrator_) {
    std::cout << "AudioExhibit: копирование\n";
}
AudioExhibit::AudioExhibit(AudioExhibit&& other)
    : BaseExhibit(std::move(other)), audioLength_(other.audioLength_), narrator_(other.narrator_) {
    std::cout << "AudioExhibit: перемещение\n";
}
AudioExhibit::~AudioExhibit() { std::cout << "~AudioExhibit\n"; }
std::string AudioExhibit::Describe() const {
    return "Аудио: " + GetTitle() + "; диктор " + narrator_ + "; " + std::to_string(audioLength_) + " сек.";
}
void AudioExhibit::PresentMaterial() const {
    std::cout << "Аудиозапись: " << GetTitle() << " / " << GetCaption() << '\n';
}
bool AudioExhibit::PlayFragment(int start, int end) const {
    if (!IsAvailable() || start < 0 || end <= start || end > audioLength_) return false;
    std::cout << "Фрагмент: " << start << "-" << end << " сек.\n";
    return true;
}
std::unique_ptr<BaseExhibit> AudioExhibit::Clone() const { return std::make_unique<AudioExhibit>(*this); }
std::unique_ptr<BaseExhibit> AudioExhibit::ShallowClone() const {
    auto copy = std::make_unique<AudioExhibit>(*this);
    copy->ShareMaterialWith(*this);
    return copy;
}

