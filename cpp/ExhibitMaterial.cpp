#include "ExhibitMaterial.hpp"
#include <utility>

ExhibitMaterial::ExhibitMaterial(std::string source, std::string caption)
    : source_(std::move(source)), caption_(std::move(caption)) {}
const std::string& ExhibitMaterial::GetSource() const { return source_; }
const std::string& ExhibitMaterial::GetCaption() const { return caption_; }
void ExhibitMaterial::UpdateCaption(const std::string& caption) { caption_ = caption; }
std::shared_ptr<ExhibitMaterial> ExhibitMaterial::Clone() const {
    return std::make_shared<ExhibitMaterial>(*this);
}

