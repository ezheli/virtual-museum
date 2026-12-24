#include "Museum.hpp"

#include "Exhibit.hpp"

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
    for (const auto& exhibit : exhibits_)
    {
        exhibit->museumId_ = 0;
    }
    std::cout << "Уничтожен музей #" << id_ << " «" << name_ << "»\n";
}

int Museum::GetId() const
{
    return id_;
}

void Museum::ShowHall() const
{
    hall_.ShowExhibits();
}

bool Museum::CheckMembership(const std::shared_ptr<Exhibit>& exhibit) const
{
    if (!exhibit || exhibit->museumId_ != id_)
    {
        std::cout << "Отказ: экспонат не зарегистрирован в этом музее.\n";
        return false;
    }
    return true;
}

bool Museum::RegisterExhibit(const std::shared_ptr<Exhibit>& exhibit)
{
    if (!exhibit || exhibit->museumId_ != 0 || exhibit->GetStatus() == ExhibitStatus::Archived)
    {
        std::cout << "Отказ: экспонат отсутствует, уже зарегистрирован или архивирован.\n";
        return false;
    }
    exhibits_.push_back(exhibit);
    exhibit->museumId_ = id_;
    std::cout << "Зарегистрирован экспонат «" << exhibit->GetTitle() << "»\n";
    return true;
}

bool Museum::PlaceExhibit(const std::shared_ptr<Exhibit>& exhibit)
{
    return CheckMembership(exhibit) && hall_.AddExhibit(exhibit);
}

bool Museum::DisplayExhibit(const std::shared_ptr<Exhibit>& exhibit)
{
    return CheckMembership(exhibit) && exhibit->Display();
}

bool Museum::ArchiveExhibit(const std::shared_ptr<Exhibit>& exhibit)
{
    if (!CheckMembership(exhibit) || !exhibit->Archive())
    {
        return false;
    }
    if (hall_.ContainsExhibit(exhibit))
    {
        hall_.RemoveExhibit(exhibit);
    }
    return true;
}

void Museum::ShowCatalog() const
{
    std::cout << "Каталог музея «" << name_ << "»: " << description_ << '\n';
    if (exhibits_.empty())
    {
        std::cout << "  Каталог пуст.\n";
    }
    for (const auto& exhibit : exhibits_)
    {
        exhibit->Describe();
    }
}
