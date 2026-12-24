#pragma once

class IPreviewable {
public:
    virtual ~IPreviewable() noexcept = default;
    virtual void Preview() const = 0;
};
