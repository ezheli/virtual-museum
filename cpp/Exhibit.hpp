#pragma once

#include <string>

class Hall;
class Museum;

enum class ExhibitStatus
{
    Created,
    Displayed,
    Archived
};

class Exhibit
{
public:
    Exhibit(std::string title, std::string description);
    ~Exhibit();

    Exhibit(const Exhibit&) = delete;
    Exhibit& operator=(const Exhibit&) = delete;

    int GetId() const;
    const std::string& GetTitle() const;
    ExhibitStatus GetStatus() const;
    bool IsAvailable() const;
    void Describe() const;
    bool View() const;

private:
    friend class Hall;
    friend class Museum;

    static int GenerateId();
    bool Display();
    bool Archive();

    int id_;
    std::string title_;
    std::string description_;
    ExhibitStatus status_ = ExhibitStatus::Created;
    Museum* museum_ = nullptr;
    Hall* hall_ = nullptr;
};
