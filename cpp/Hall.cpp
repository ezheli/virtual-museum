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
    for (const auto& observer : exhibits_)
    {
        if (auto exhibit = observer.lock())
        {
            if (exhibit->IsAvailable())
            {
                exhibit->Archive();
            }
            exhibit->hallId_ = 0;
            exhibit->hallName_.clear();
        }
    }
    std::cout << "Уничтожен зал #" << id_ << " «" << name_ << "»\n";
}

int Hall::GetId() const
{
    return id_;
}

std::string Hall::GetName() const
{
    return name_;
}

bool Hall::ContainsExhibit(const std::shared_ptr<Exhibit>& exhibit) const
{
    return exhibit && exhibit->hallId_ == id_;
}

bool Hall::AddExhibit(const std::shared_ptr<Exhibit>& exhibit)
{
    if (!exhibit || exhibit->hallId_ != 0 || exhibit->GetStatus() == ExhibitStatus::Archived)
    {
        std::cout << "Отказ: экспонат отсутствует, уже размещён или архивирован.\n";
        return false;
    }
    auto hallName = name_;
    exhibits_.push_back(exhibit);
    exhibit->hallName_ = std::move(hallName);
    exhibit->hallId_ = id_;
    std::cout << "Размещён экспонат «" << exhibit->GetTitle() << "» в зале «" << name_ << "»\n";
    return true;
}

bool Hall::RemoveExhibit(const std::shared_ptr<Exhibit>& exhibit)
{
    if (!ContainsExhibit(exhibit) || exhibit->IsAvailable())
    {
        std::cout << "Отказ: экспонат отсутствует в зале или ещё выставлен.\n";
        return false;
    }

    const auto position = std::find_if(exhibits_.begin(), exhibits_.end(),
        [&exhibit](const auto& observer) { return observer.lock() == exhibit; });
    if (position == exhibits_.end())
    {
        return false;
    }

    exhibits_.erase(position);
    exhibit->hallId_ = 0;
    exhibit->hallName_.clear();
    return true;
}

void Hall::ShowExhibits() const
{
    std::cout << "Зал «" << name_ << "»: " << description_ << '\n';
    if (exhibits_.empty())
    {
        std::cout << "  Зал пуст.\n";
    }
    for (const auto& observer : exhibits_)
    {
        if (auto exhibit = observer.lock())
        {
            exhibit->Describe();
        }
    }
}
