#include "Museum.hpp"
#include "Exhibit.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

int Museum::GenerateId()
{
    static int nextId = 1;
    return nextId++;
}

Museum::Museum(std::string name, std::string description,
               std::string hallName, std::string hallDescription)
    : id_(GenerateId()), name_(std::move(name)), description_(std::move(description)),
      hall_(std::move(hallName), std::move(hallDescription))
{
    std::cout << "Создан музей #" << id_ << " «" << name_ << "»\n";
}

Museum::~Museum()
{
    for (Exhibit* exhibit : exhibits_)
    {
        exhibit->museum_ = nullptr;
    }
    std::cout << "Уничтожен музей #" << id_ << " «" << name_ << "»\n";
}

int Museum::GetId() const
{
    return id_;
}

const Hall& Museum::GetHall() const
{
    return hall_;
}

bool Museum::CheckMembership(const Exhibit& exhibit) const
{
    if (exhibit.museum_ != this)
    {
        std::cout << "Отказ: экспонат не зарегистрирован в этом музее.\n";
        return false;
    }
    return true;
}

bool Museum::RegisterExhibit(Exhibit& exhibit)
{
    if (exhibit.museum_ != nullptr || exhibit.GetStatus() == ExhibitStatus::Archived)
    {
        std::cout << "Отказ: экспонат уже зарегистрирован или архивирован.\n";
        return false;
    }
    exhibits_.push_back(&exhibit);
    exhibit.museum_ = this;
    std::cout << "Зарегистрирован экспонат «" << exhibit.GetTitle() << "»\n";
    return true;
}

bool Museum::PlaceExhibit(Exhibit& exhibit)
{
    return CheckMembership(exhibit) && hall_.AddExhibit(exhibit);
}

bool Museum::DisplayExhibit(Exhibit& exhibit)
{
    return CheckMembership(exhibit) && exhibit.Display();
}

bool Museum::ArchiveExhibit(Exhibit& exhibit)
{
    return CheckMembership(exhibit) && exhibit.Archive();
}

void Museum::UnregisterExhibit(Exhibit& exhibit)
{
    if (exhibit.hall_ == &hall_)
    {
        hall_.DetachExhibit(exhibit);
    }
    const auto position = std::find(exhibits_.begin(), exhibits_.end(), &exhibit);
    if (position != exhibits_.end())
    {
        exhibits_.erase(position);
    }
    exhibit.museum_ = nullptr;
}

void Museum::ShowCatalog() const
{
    std::cout << "Каталог музея «" << name_ << "»: " << description_ << '\n';
    if (exhibits_.empty())
    {
        std::cout << "  Каталог пуст.\n";
    }
    for (const Exhibit* exhibit : exhibits_)
    {
        exhibit->Describe();
    }
}
