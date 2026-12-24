#pragma once
#include <memory>
#include <string>

class ExhibitMaterial {
    std::string source_;
    std::string caption_;
public:
    ExhibitMaterial(std::string source, std::string caption);
    const std::string& GetSource() const;
    const std::string& GetCaption() const;
    void UpdateCaption(const std::string& caption);
    std::shared_ptr<ExhibitMaterial> Clone() const;
};

