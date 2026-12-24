#include "Exhibit.hpp"

#include "Hall.hpp"
#include "Museum.hpp"

#include <iostream>
#include <utility>

int Exhibit::GenerateId()
{
    static int nextId = 1;
    return nextId++;
}

Exhibit::Exhibit(std::string title, std::string description)
    : id_(GenerateId()), title_(std::move(title)), description_(std::move(description))
{
    std::cout << "Создан экспонат #" << id_ << " «" << title_ << "»\n";
}

Exhibit::~Exhibit()
{
    if (museum_ != nullptr)
    {
        museum_->UnregisterExhibit(*this);
    }
    std::cout << "Уничтожен экспонат #" << id_ << " «" << title_ << "»\n";
}

int Exhibit::GetId() const
{
    return id_;
}

const std::string& Exhibit::GetTitle() const
{
    return title_;
}

ExhibitStatus Exhibit::GetStatus() const
{
    return status_;
}

bool Exhibit::IsAvailable() const
{
    return status_ == ExhibitStatus::Displayed && hall_ != nullptr;
}

bool Exhibit::Display()
{
    if (status_ != ExhibitStatus::Created || hall_ == nullptr)
    {
        std::cout << "Отказ: выставить можно только созданный экспонат в зале.\n";
        return false;
    }
    status_ = ExhibitStatus::Displayed;
    std::cout << "Выставлен экспонат «" << title_ << "»\n";
    return true;
}

bool Exhibit::Archive()
{
    if (status_ != ExhibitStatus::Displayed)
    {
        std::cout << "Отказ: архивировать можно только выставленный экспонат.\n";
        return false;
    }
    status_ = ExhibitStatus::Archived;
    if (hall_ != nullptr)
    {
        hall_->RemoveExhibit(*this);
    }
    std::cout << "Архивирован экспонат «" << title_ << "»\n";
    return true;
}

void Exhibit::Describe() const
{
    const char* statusText = "Создан";
    switch (status_)
    {
    case ExhibitStatus::Created: break;
    case ExhibitStatus::Displayed: statusText = "Выставлен"; break;
    case ExhibitStatus::Archived: statusText = "Архивирован"; break;
    }
    std::cout << "#" << id_ << " «" << title_ << "» | " << statusText
              << " | Зал: " << (hall_ != nullptr ? hall_->GetName() : "отсутствует") << '\n';
}

bool Exhibit::View() const
{
    if (!IsAvailable())
    {
        std::cout << "Отказ: «" << title_ << "» недоступен для просмотра.\n";
        return false;
    }
    std::cout << "Просмотр «" << title_ << "»: " << description_ << '\n';
    return true;
}
