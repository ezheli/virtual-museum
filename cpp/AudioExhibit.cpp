#include "Diagnostics.hpp"
#include "AudioExhibit.hpp"
#include "MuseumException.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

AudioExhibit::AudioExhibit(std::string title, std::string description, std::string author,
                           std::string period, int duration, std::shared_ptr<ExhibitMaterial> material,
                           int audioLength, std::string narrator)
    : BaseExhibit(std::move(title), std::move(description), std::move(author),
                  std::move(period), duration, std::move(material)),
      audioLength_(audioLength), narrator_(std::make_shared<const std::string>(std::move(narrator))) {
    if (audioLength <= 0 || duration < audioLength)
        throw MuseumException("Недопустимая длительность аудиозаписи или осмотра.");
    if (traceLifetime) std::cout << "AudioExhibit: конструктор с параметрами\n";
}
AudioExhibit::AudioExhibit(const AudioExhibit& other)
    : BaseExhibit(other), audioLength_(other.audioLength_), narrator_(other.narrator_) {
    if (traceLifetime) std::cout << "AudioExhibit: копирование\n";
}
AudioExhibit::AudioExhibit(AudioExhibit&& other) noexcept
    : BaseExhibit(std::move(other)), audioLength_(other.audioLength_), narrator_(other.narrator_) {
    if (traceLifetime) std::cout << "AudioExhibit: перемещение\n";
}
AudioExhibit::~AudioExhibit() noexcept { if (traceLifetime) std::cout << "~AudioExhibit\n"; }
std::string AudioExhibit::Describe() const {
    return DescribeCommon() + "; аудио" + "; диктор " + *narrator_ + "; " + std::to_string(audioLength_) + " сек.";
}
void AudioExhibit::Preview() const {
    if (!IsAvailable()) throw MuseumException("Предпросмотр недоступен.");
    std::cout << "Предпросмотр аудио: " << GetTitle() << '\n';
}
void AudioExhibit::PresentMaterial() const {
    std::cout << "Аудиозапись: " << GetTitle() << " / " << GetCaption() << '\n';
}
bool AudioExhibit::PlayFragment(int start, int end) const {
    if (!IsAvailable() || start < 0 || end <= start || end > audioLength_)
        throw MuseumException("Недоступный экспонат или границы фрагмента вне записи.");
    std::cout << "Фрагмент: " << start << "-" << end << " сек.\n";
    return true;
}
std::unique_ptr<BaseExhibit> AudioExhibit::Clone() const { return std::make_unique<AudioExhibit>(*this); }
std::unique_ptr<BaseExhibit> AudioExhibit::ShallowClone() const {
    auto copy = std::make_unique<AudioExhibit>(*this);
    copy->ShareMaterialWith(*this);
    return copy;
}

