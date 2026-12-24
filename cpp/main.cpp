#include "Exhibit.hpp"
#include "Museum.hpp"

#include <iostream>
#include <memory>
#include <utility>

#ifdef _WIN32
#include <Windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << std::boolalpha;
    std::cout << "=== 1. Композиция, агрегация, правила музея ===\n";
    auto painting = std::make_shared<Exhibit>("Морской пейзаж", "Картина с видом на море.");
    auto sketch = std::make_shared<Exhibit>("Эскиз корабля", "Карандашный рисунок.");
    {
        Museum museum("Виртуальный музей", "Коллекция искусства.",
                      "Морская живопись", "Картины и эскизы.");
        museum.ShowHall();
        museum.ShowCatalog();

        museum.PlaceExhibit(painting);
        museum.RegisterExhibit(painting);
        painting->Describe();
        museum.ArchiveExhibit(painting);
        museum.DisplayExhibit(painting);
        museum.PlaceExhibit(painting);
        museum.PlaceExhibit(painting);

        museum.DisplayExhibit(painting);
        painting->View();
        museum.ShowHall();
        museum.ArchiveExhibit(painting);
        painting->View();
        museum.PlaceExhibit(painting);

        museum.RegisterExhibit(sketch);
        museum.PlaceExhibit(sketch);
        museum.ShowHall();
        museum.ShowCatalog();
        std::cout << "Владельцев эскиза (внешний код и каталог): " << sketch.use_count() << '\n';
        std::cout << "Выход из вложенного блока.\n";
    }
    std::cout << "Музей и зал уничтожены. Внешние экспонаты:\n";
    painting->Describe();
    sketch->Describe();
    std::cout << "Владельцев эскиза после уничтожения музея: " << sketch.use_count() << '\n';

    std::cout << "\n=== 2. Значение и unique_ptr ===\n";
    Exhibit local("Этюд", "Локальный объект.");
    local.Describe();
    {
        auto dynamicExhibit = std::make_unique<Exhibit>("Гравюра", "Оттиск на бумаге.");
        auto owner = std::move(dynamicExhibit);
        std::cout << "Исходный unique_ptr пуст: " << !dynamicExhibit << '\n';
        owner->Describe();
        std::cout << "Выход из блока unique_ptr.\n";
    }

    std::cout << "\n=== 3. shared_ptr и weak_ptr ===\n";
    std::weak_ptr<Exhibit> observer;
    {
        auto owner = std::make_shared<Exhibit>("Миниатюра", "Маленький портрет.");
        observer = owner;
        std::cout << "Владельцев: " << owner.use_count() << '\n';
        {
            auto copy = owner;
            std::cout << "После копирования: " << owner.use_count() << '\n';
            if (auto locked = observer.lock())
            {
                std::cout << "lock() успешен. Владельцев: " << owner.use_count() << '\n';
                locked->Describe();
            }
            std::cout << "После выхода из блока lock(): " << owner.use_count() << '\n';
        }
        std::cout << "После уничтожения копии: " << owner.use_count() << '\n';
        std::cout << "Выход последнего владельца.\n";
    }
    if (!observer.lock())
    {
        std::cout << "lock() вернул пустой указатель: объект уничтожен.\n";
    }

    std::cout << "\n=== 4. Динамический массив объектов ===\n";
    {
        auto row = std::make_unique<Exhibit[]>(2);
        row[0].Describe();
        row[1].Describe();
    }

    std::cout << "\n=== 5. Массив динамических объектов ===\n";
    {
        auto shelf = std::make_unique<std::unique_ptr<Exhibit>[]>(2);
        shelf[0] = std::make_unique<Exhibit>("Мозаика", "Выкладка из камня.");
        shelf[1] = std::make_unique<Exhibit>("Фотография", "Снимок экспозиции.");
        for (int i = 0; i < 2; ++i)
        {
            shelf[i]->Describe();
        }
    }
    std::cout << "\nЗавершение main.\n";
}
