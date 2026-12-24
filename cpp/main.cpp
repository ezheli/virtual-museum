#include "ImageExhibit.hpp"
#include "AudioExhibit.hpp"
#include "Museum.hpp"
#include <iostream>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

void ShowResult(const std::string& action, bool result) {
    std::cout << action << ": " << (result ? "успех" : "отказ") << '\n';
}
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    auto painting = std::make_shared<ImageExhibit>("Лунная ночь", "Пейзаж", "А. Куинджи",
        "1880", 90, std::make_shared<ExhibitMaterial>("moon.jpg", "Исходная подпись"), 1200, 900, 300);
    auto audio = std::make_shared<AudioExhibit>("Голос музея", "Экскурсия", "Музей",
        "2026", 120, std::make_shared<ExhibitMaterial>("voice.mp3", "Вступление"), 90, "Анна");
    {
        Museum museum("Виртуальный музей", "Бесплатное посещение");
        int hall = museum.AddHall("Пейзажи", "Изобразительное искусство");
        int second = museum.AddHall("Аудиозал", "Записи");
        ShowResult("Размещение до регистрации", museum.PlaceExhibit(painting->GetId(), hall));
        ShowResult("Регистрация картины", museum.RegisterExhibit(painting));
        ShowResult("Повторная регистрация", museum.RegisterExhibit(painting));
        ShowResult("Чужой ID", museum.PlaceExhibit(99999, hall));
        ShowResult("Архивирование до выставления", museum.ArchiveExhibit(painting->GetId()));
        ShowResult("Выставление без зала", museum.DisplayExhibit(painting->GetId()));
        ShowResult("Размещение картины", museum.PlaceExhibit(painting->GetId(), hall));
        ShowResult("Повторное размещение", museum.PlaceExhibit(painting->GetId(), second));
        ShowResult("Выставление картины", museum.DisplayExhibit(painting->GetId()));
        painting->Present();
        ShowResult("Увеличение 200%", painting->Zoom(200));
        ShowResult("Увеличение 400%", painting->Zoom(400));
        ShowResult("Регистрация аудио", museum.RegisterExhibit(audio));
        ShowResult("Размещение аудио", museum.PlaceExhibit(audio->GetId(), hall));
        ShowResult("Выставление аудио", museum.DisplayExhibit(audio->GetId()));
        ShowResult("Перемещение аудио", museum.MoveExhibit(audio->GetId(), second));
        audio->Present();
        ShowResult("Фрагмент 10-30", audio->PlayFragment(10, 30));
        ShowResult("Фрагмент 80-100", audio->PlayFragment(80, 100));
        museum.ShowHall(hall);
        museum.ShowHall(second);
        ShowResult("Архивирование картины", museum.ArchiveExhibit(painting->GetId()));
        ShowResult("Просмотр архивной", painting->View());
        ShowResult("Размещение архивной", museum.PlaceExhibit(painting->GetId(), hall));
        museum.ShowCatalog();
        ShowResult("Картина в каталоге", static_cast<bool>(museum.FindExhibit(painting->GetId())));
        std::cout << "Владельцы картины: " << painting.use_count() << '\n';
    }
    std::cout << "После уничтожения музея: " << painting->Describe() << '\n';
    std::cout << "Владельцы картины: " << painting.use_count() << '\n';
    {
        auto shallow = painting->ShallowClone();
        auto deep = painting->Clone();
        shallow->UpdateCaption("Общая подпись");
        std::cout << "После поверхностной: оригинал = " << painting->GetCaption()
                  << ", копия = " << shallow->GetCaption() << '\n';
        deep->UpdateCaption("Независимая подпись");
        std::cout << "После глубокой: оригинал = " << painting->GetCaption()
                  << ", копия = " << deep->GetCaption() << '\n';
        std::cout << "Клон: " << deep->Describe() << "; создан = "
                  << (deep->GetStatus() == ExhibitStatus::Created) << '\n';
        ImageExhibit original;
        ImageExhibit copied(original);
        ImageExhibit moved(std::move(copied));
        original = moved;
        original = original;
        copied = std::move(moved);
        std::cout << "Присваивание: #" << original.GetId() << " / " << original.GetCaption() << '\n';
    }
    std::cout << "Полиморфный массив\n";
    {
        std::unique_ptr<BaseExhibit> exhibits[] = { painting->Clone(), audio->Clone() };
        for (const auto& exhibit : exhibits) std::cout << exhibit->Describe() << '\n';
        auto owner = std::move(exhibits[0]);
        std::cout << "Исходный unique_ptr пуст: " << !exhibits[0] << '\n';
    }
    {
        std::cout << "Динамический массив изображений\n";
        auto row = std::make_unique<ImageExhibit[]>(2);
        std::cout << row[0].Describe() << '\n' << row[1].Describe() << '\n';
    }
    std::string title = painting->GetTitle();
    auto position = title.find("ночь");
    std::cout << "Строка: " << title + " — музей" << "; найдено: "
              << (position != std::string::npos) << "; подстрока: " << title.substr(position)
              << "; сравнение: " << (title == "Лунная ночь") << '\n';
    std::weak_ptr<BaseExhibit> observer;
    {
        auto temporary = std::make_shared<ImageExhibit>();
        observer = temporary;
        auto secondOwner = temporary;
        std::cout << "shared_ptr: " << temporary.use_count() << "; lock: "
                  << static_cast<bool>(observer.lock()) << '\n';
        secondOwner.reset();
        std::cout << "shared_ptr после сброса: " << temporary.use_count() << '\n';
    }
    std::cout << "lock после уничтожения: " << static_cast<bool>(observer.lock()) << '\n';
}

