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
    Exhibit(std::string title = "Учебный экспонат", std::string description = "Материал для демонстрации массива.");
    ~Exhibit();

    Exhibit(const Exhibit&) = delete;
    Exhibit& operator=(const Exhibit&) = delete;

    int GetId() const;
    std::string GetTitle() const;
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
    int museumId_ = 0;
    int hallId_ = 0;
    std::string hallName_;
};
