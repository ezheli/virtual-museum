#include "Hall.hpp"
#include "Exhibit.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

int Hall::GenerateId()
{
    static int nextId = 1;
    return nextId++;
}

Hall::Hall(std::string name, std::string description)
    : id_(GenerateId()), name_(std::move(name)), description_(std::move(description))
{
    std::cout << "Создан зал #" << id_ << " «" << name_ << "»\n";
}

Hall::~Hall()
{
    // Убираем связи, не удаляя экспонаты, принадлежащие внешнему коду.
    while (!exhibits_.empty())
    {
        Exhibit& exhibit = *exhibits_.back();
        if (exhibit.IsAvailable())
        {
            exhibit.Archive();
        }
        else
        {
            DetachExhibit(exhibit);
        }
    }
    std::cout << "Уничтожен зал #" << id_ << " «" << name_ << "»\n";
}

int Hall::GetId() const
{
    return id_;
}

const std::string& Hall::GetName() const
{
    return name_;
}

bool Hall::ContainsExhibit(const Exhibit& exhibit) const
{
    return std::find(exhibits_.begin(), exhibits_.end(), &exhibit) != exhibits_.end();
}

bool Hall::AddExhibit(Exhibit& exhibit)
{
    if (exhibit.hall_ != nullptr || exhibit.GetStatus() == ExhibitStatus::Archived)
    {
        std::cout << "Отказ: экспонат уже размещён или архивирован.\n";
        return false;
    }
    exhibits_.push_back(&exhibit);
    exhibit.hall_ = this;
    std::cout << "Размещён экспонат «" << exhibit.GetTitle() << "» в зале «" << name_ << "»\n";
    return true;
}

bool Hall::RemoveExhibit(Exhibit& exhibit)
{
    if (!ContainsExhibit(exhibit) || exhibit.IsAvailable())
    {
        std::cout << "Отказ: экспонат отсутствует в зале или ещё выставлен.\n";
        return false;
    }
    DetachExhibit(exhibit);
    return true;
}

void Hall::DetachExhibit(Exhibit& exhibit)
{
    const auto position = std::find(exhibits_.begin(), exhibits_.end(), &exhibit);
    if (position != exhibits_.end())
    {
        exhibits_.erase(position);
        exhibit.hall_ = nullptr;
    }
}

void Hall::ShowExhibits() const
{
    std::cout << "Зал «" << name_ << "»: " << description_ << '\n';
    if (exhibits_.empty())
    {
        std::cout << "  Зал пуст.\n";
    }
    for (const Exhibit* exhibit : exhibits_)
    {
        exhibit->Describe();
    }
}
