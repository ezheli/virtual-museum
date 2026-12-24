#include "Exhibit.hpp"
#include "Museum.hpp"

#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=== 1. Композиция, агрегация, правила музея ===\n";
    Exhibit painting("Морской пейзаж", "Картина с видом на море.");
    Exhibit sketch("Эскиз корабля", "Карандашный рисунок.");
    {
        Museum museum("Виртуальный музей", "Коллекция искусства.",
                      "Морская живопись", "Картины и эскизы.");
        museum.GetHall().ShowExhibits();
        museum.ShowCatalog();
        museum.PlaceExhibit(painting);     // Незарегистрированный экспонат.
        museum.RegisterExhibit(painting);
        painting.Describe();
        museum.ArchiveExhibit(painting);   // До выставления: отказ.
        museum.DisplayExhibit(painting);   // Без зала: отказ.
        museum.PlaceExhibit(painting);
        museum.PlaceExhibit(painting);     // Повторное размещение: отказ.
        museum.DisplayExhibit(painting);
        painting.View();
        museum.GetHall().ShowExhibits();
        museum.ArchiveExhibit(painting);
        painting.View();                  // После архива: отказ.
        museum.PlaceExhibit(painting);     // Архивный экспонат: отказ.
        museum.RegisterExhibit(sketch);
        museum.PlaceExhibit(sketch);
        museum.GetHall().ShowExhibits();
        museum.ShowCatalog();
        std::cout << "Выход из вложенного блока.\n";
    }
    std::cout << "Музей и зал уничтожены. Внешние экспонаты:\n";
    painting.Describe();
    sketch.Describe();

    std::cout << "\n=== 2. Ссылка, указатель, динамический объект ===\n";
    Exhibit& reference = sketch;
    Exhibit* alias = &sketch;
    reference.Describe();
    alias->Describe();
    alias = nullptr;

    Exhibit* dynamicExhibit = new Exhibit("Гравюра", "Оттиск на бумаге.");
    dynamicExhibit->Describe();
    delete dynamicExhibit;
    dynamicExhibit = nullptr;

    std::cout << "\n=== 3. Динамический массив объектов ===\n";
    Exhibit* row = new Exhibit[2]{
        {"Акварель", "Работа на бумаге."},
        {"Портрет", "Живописный портрет."}
    };
    row[0].Describe();
    row[1].Describe();
    delete[] row;
    row = nullptr;

    std::cout << "\n=== 4. Массив динамических объектов ===\n";
    Exhibit** shelf = new Exhibit*[2]{};
    shelf[0] = new Exhibit("Мозаика", "Выкладка из камня.");
    shelf[1] = new Exhibit("Фотография", "Снимок экспозиции.");
    for (int i = 0; i < 2; ++i)
    {
        shelf[i]->Describe();
        delete shelf[i];
        shelf[i] = nullptr;
    }
    delete[] shelf;
    shelf = nullptr;

    std::cout << "\nЗавершение main.\n";
}
