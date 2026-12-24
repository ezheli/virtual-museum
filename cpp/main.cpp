#include "ImageExhibit.hpp"
#include "Diagnostics.hpp"
#include "AudioExhibit.hpp"
#include "Museum.hpp"
#include "MuseumException.hpp"
#include "Visit.hpp"
#include "DurationStatistics.hpp"
#include "ExhibitSelection.hpp"
#include <iostream>
#include <algorithm>
#include <ranges>
#include <span>
#include <iterator>
#include <tuple>
#include <utility>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

void ShowResult(const std::string& action, bool result) {
    std::cout << action << ": " << (result ? "успех" : "отказ") << '\n';
}
template<class Action>
void Attempt(const std::string& action, Action operation) {
    try { ShowResult(action, operation()); }
    catch (const MuseumException& error) {
        std::cout << action << ": MuseumException: " << error.what() << '\n';
    }
}
void ShowPreview(const IPreviewable& exhibit) { exhibit.Preview(); }

void ShowCollectionDemo(const Museum& museum, int paintingId, int audioId) {
    std::cout << "\n=== ЛР 7: коллекции и алгоритмы ===\n";
    const auto counts = museum.GetStatusCounts();
    std::cout << "Статусы (создан/выставлен/архив): " << counts[0] << '/' << counts[1] << '/' << counts[2] << '\n';
    const auto catalog = museum.GetCatalog();
    const auto byDuration = [](const auto& a, const auto& b) {
        return std::pair(a->GetRecommendedDuration(), a->GetId()) <
               std::pair(b->GetRecommendedDuration(), b->GetId());
    };
    std::cout << "min_element / max_element: "
              << (*std::min_element(catalog.begin(), catalog.end(), byDuration))->GetTitle()
              << " / " << (*std::max_element(catalog.begin(), catalog.end(), byDuration))->GetTitle() << '\n';
    std::cout << "variant ID: " << museum.Search(ExhibitQuery{paintingId})->GetTitle()
              << "; название: " << museum.Search(ExhibitQuery{std::string("Голос музея")})->GetId() << '\n';
    ShowResult("variant: отсутствующий ID", !museum.Search(ExhibitQuery{-1}));
    std::cout << "copy: " << catalog.size() << '\n';
    const auto displayed = [](const auto& item) { return item->IsAvailable(); };
    std::vector<std::shared_ptr<BaseExhibit>> available;
    std::copy_if(catalog.begin(), catalog.end(), std::back_inserter(available), displayed);
    std::cout << "copy_if: " << available.size() << '\n';
    std::sort(available.begin(), available.end(), [](const auto& a, const auto& b) {
        return std::tuple(a->GetTitle(), a->GetId()) < std::tuple(b->GetTitle(), b->GetId());
    });
    std::cout << "sort:";
    for (const auto& exhibit : available) std::cout << ' ' << exhibit->GetTitle();
    std::cout << '\n';
    {
        std::span<const std::shared_ptr<BaseExhibit>> page(available);
        std::cout << "span (первая строка): " << page.first(1).front()->GetTitle() << '\n';
    }
    auto titleOf = [](const auto& exhibit) { return exhibit->GetTitle(); };
    std::vector<int> ids;
    std::transform(available.begin(), available.end(), std::back_inserter(ids),
        [](const auto& exhibit) { return exhibit->GetId(); });
    std::cout << "transform: ID";
    for (int id : ids) std::cout << ' ' << id;
    std::cout << "\nviews::filter + transform:";
    for (const auto& title : catalog | std::views::filter(displayed) | std::views::transform(titleOf))
        std::cout << ' ' << title;
    std::cout << '\n';
    ShowResult("find: картина в списке ID", std::find(ids.begin(), ids.end(), paintingId) != ids.end());
    std::cout << "find_if: " << museum.FindExhibit(audioId)->GetTitle() << '\n';
    ids.erase(std::remove(ids.begin(), ids.end(), paintingId), ids.end());
    std::cout << "erase по значению: " << ids.size() << '\n';
    available.erase(std::remove_if(available.begin(), available.end(), [audioId](const auto& exhibit) {
        return exhibit->GetId() == audioId;
    }), available.end());
    std::cout << "erase_if по условию: " << available.size() << '\n';
    ShowResult("any_of: есть выставленные", std::any_of(catalog.begin(), catalog.end(), displayed));
    int limit = 100;
    auto byValue = [limit](const auto& exhibit) { return exhibit->GetRecommendedDuration() <= limit; };
    auto byReference = [&limit](const auto& exhibit) { return exhibit->GetRecommendedDuration() <= limit; };
    limit = 150;
    auto audio = museum.FindExhibit(audioId);
    std::cout << "Захват значения / ссылки после изменения 100 -> 150: "
              << byValue(audio) << " / " << byReference(audio) << '\n';
    auto sizeOf = [](const auto& collection) { return collection.size(); };
    std::cout << "Обобщённая лямбда array/vector: " << sizeOf(counts) << '/' << sizeOf(catalog) << '\n';
}

int main(int argc, char** argv) {
#ifdef _WIN32
    struct ConsoleEncoding {
        UINT original = GetConsoleOutputCP();
        ~ConsoleEncoding() { if (original) SetConsoleOutputCP(original); }
    } encoding;
    SetConsoleOutputCP(CP_UTF8);
#endif
    const std::string option = argc > 1 ? argv[1] : "";
    if (option != "--labs") return RunConsole(option == "--empty");
    traceLifetime = true;
    auto painting = std::make_shared<ImageExhibit>("Лунная ночь", "Пейзаж", "А. Куинджи",
        "1880", 90, std::make_shared<ExhibitMaterial>("moon.jpg", "Исходная подпись"), 1200, 900, 300);
    auto audio = std::make_shared<AudioExhibit>("Голос музея", "Экскурсия", "Музей",
        "2026", 120, std::make_shared<ExhibitMaterial>("voice.mp3", "Вступление"), 90, "Анна");
    {
        Museum museum("Виртуальный музей", "Бесплатное посещение");
        int hall = museum.AddHall("Пейзажи", "Изобразительное искусство");
        int second = museum.AddHall("Аудиозал", "Записи");
        Attempt("Размещение до регистрации", [&] { return museum.PlaceExhibit(painting->GetId(), hall); });
        Attempt("Регистрация картины", [&] { return museum.RegisterExhibit(painting); });
        Attempt("Повторная регистрация", [&] { return museum.RegisterExhibit(painting); });
        Attempt("Чужой ID", [&] { return museum.PlaceExhibit(99999, hall); });
        Attempt("Архивирование до выставления", [&] { return museum.ArchiveExhibit(painting->GetId()); });
        Attempt("Выставление без зала", [&] { return museum.DisplayExhibit(painting->GetId()); });
        Attempt("Размещение картины", [&] { return museum.PlaceExhibit(painting->GetId(), hall); });
        Attempt("Повторное размещение", [&] { return museum.PlaceExhibit(painting->GetId(), second); });
        Attempt("Выставление картины", [&] { return museum.DisplayExhibit(painting->GetId()); });
        painting->Present();
        Attempt("Увеличение 200%", [&] { return painting->Zoom(200); });
        Attempt("Увеличение 400%", [&] { return painting->Zoom(400); });
        Attempt("Регистрация аудио", [&] { return museum.RegisterExhibit(audio); });
        Attempt("Размещение аудио", [&] { return museum.PlaceExhibit(audio->GetId(), hall); });
        Attempt("Выставление аудио", [&] { return museum.DisplayExhibit(audio->GetId()); });
        Attempt("Перемещение аудио", [&] { return museum.MoveExhibit(audio->GetId(), second); });
        audio->Present();
        Attempt("Фрагмент 10-30", [&] { return audio->PlayFragment(10, 30); });
        Attempt("Фрагмент 80-100", [&] { return audio->PlayFragment(80, 100); });
        std::cout << "\n=== ЛР 6: статический полиморфизм ===\n";
        std::cout << "По ID: " << museum.FindExhibit(painting->GetId())->GetTitle() << '\n';
        std::cout << "По названию: " << museum.FindExhibit(audio->GetTitle())->GetId() << '\n';
        ShowResult("Отсутствующее название", !museum.FindExhibit("Неизвестный экспонат"));
        ViewingDuration imageTime(painting->GetRecommendedDuration()), audioTime(audio->GetRecommendedDuration());
        auto total = imageTime + audioTime;
        std::cout << "Сложение: " << imageTime << " + " << audioTime << " = " << total << '\n';
        total += ViewingDuration(30);
        std::cout << "+= 30 с: " << total << '\n';
        std::cout << "Сравнение: == " << (total == ViewingDuration(240))
                  << ", < " << (imageTime < audioTime) << ", == разных " << (imageTime == audioTime) << '\n';
        Attempt("Переполнение длительности", [&] {
            auto maximum = ViewingDuration(std::numeric_limits<int>::max());
            maximum += ViewingDuration(1);
            return true;
        });
        std::cout << "Вывод через BaseExhibit: " << static_cast<const BaseExhibit&>(*painting)
                  << "\n" << static_cast<const BaseExhibit&>(*audio) << '\n';
        std::cout << "Среднее int: " << AverageDuration({90, 120})
                  << "; double: " << AverageDuration({90.5, 120.5}) << '\n';
        // AverageDuration({std::string("90"), std::string("120")}); // Ошибка: DurationNumber.

        ExhibitSelection<ImageExhibit> images;
        ExhibitSelection<AudioExhibit> recordings;
        images.Add(painting);
        recordings.Add(audio);
        std::cout << "Подборка изображений, поиск ID: " << images.FindBy(painting->GetId(), &ImageExhibit::GetId)->GetTitle() << '\n';
        std::cout << "Подборка аудио, поиск названия: " << recordings.FindBy(audio->GetTitle(), &AudioExhibit::GetTitle)->GetTitle() << '\n';
        std::cout << "До 100 с: изображения = " << images.GetFiltered(ViewingDuration(100)).size()
                  << ", аудио = " << recordings.GetFiltered(ViewingDuration(100)).size() << '\n';
        std::cout << "Фильтр std::function до замены: " << images.GetFiltered(ViewingDuration(200)).size() << '\n';
        images.SetFilter([](const ImageExhibit& item) { return item.GetRecommendedDuration() < 60; });
        std::cout << "Фильтр std::function после замены: " << images.GetFiltered(ViewingDuration(200)).size() << '\n';
        ShowCollectionDemo(museum, painting->GetId(), audio->GetId());
        Attempt("Повтор в подборке", [&] { images.Add(painting); return true; });
        ShowResult("Удаление из подборки", recordings.Remove(audio->GetId()));
        ShowResult("Аудио осталось в музее", static_cast<bool>(museum.FindExhibit(audio->GetId())));
        std::cout << "=== Продолжение сценариев ЛР 5 ===\n";
        BaseExhibit& base = *painting;
        std::cout << "Раннее: " << base.TypeLabel() << " / " << painting->TypeLabel() << '\n';
        std::cout << "Позднее: " << base.Describe() << '\n';
        ShowPreview(*painting); ShowPreview(*audio);
        std::cout << "dynamic_cast: изображение = " << (dynamic_cast<ImageExhibit*>(&base) != nullptr)
                  << ", аудио = " << (dynamic_cast<AudioExhibit*>(&base) != nullptr) << '\n';

        museum.MoveExhibit(audio->GetId(), hall);
        int visitor = museum.RegisterVisitor("Мария");
        auto& free = museum.StartFreeVisit(visitor);
        Attempt("Чужой зал", [&] { return free.EnterHall(99999); });
        free.EnterHall(hall);
        std::cout << "ShortestFirst: " << free.GetRecommendedExhibit()->GetTitle() << '\n';
        free.SetRecommendationPolicy(std::make_unique<AlphabeticalOrder>());
        std::cout << "AlphabeticalOrder: " << free.GetRecommendedExhibit()->GetTitle() << '\n';
        Attempt("Второе активное посещение", [&] { museum.StartFreeVisit(visitor); return true; });
        free.ViewExhibit(audio->GetId());
        std::cout << "После просмотра: " << free.GetRecommendedExhibit()->GetTitle() << '\n';
        free.ViewExhibit(audio->GetId());
        free.Finish();
        Attempt("Просмотр после завершения", [&] { return free.ViewExhibit(audio->GetId()); });

        int route = museum.CreateRoute("Знакомство", "Два экспоната");
        Attempt("Публикация пустого маршрута", [&] { return museum.PublishRoute(route); });
        auto unshown = std::make_shared<ImageExhibit>();
        museum.RegisterExhibit(unshown);
        museum.AddRouteExhibit(route, unshown->GetId());
        Attempt("Публикация с невыставленным экспонатом", [&] { return museum.PublishRoute(route); });
        museum.GetRoute(route).RemoveExhibit(unshown->GetId());
        museum.AddRouteExhibit(route, painting->GetId());
        museum.AddRouteExhibit(route, audio->GetId());
        Attempt("Повтор экспоната в маршруте", [&] { return museum.AddRouteExhibit(route, audio->GetId()); });
        museum.GetRoute(route).MoveExhibit(audio->GetId(), 0);
        museum.GetRoute(route).MoveExhibit(painting->GetId(), 0);
        std::cout << "Длительность маршрута: " << museum.GetRoute(route).GetEstimatedDuration() << '\n';
        museum.PublishRoute(route);
        auto& guided = museum.StartGuidedVisit(visitor, route);
        Attempt("Архивирование маршрута с экскурсией", [&] { return museum.ArchiveRoute(route); });
        Attempt("Архивирование экспоната в маршруте", [&] { return museum.ArchiveExhibit(painting->GetId()); });
        Attempt("Просмотр вне порядка", [&] { return guided.ViewExhibit(audio->GetId()); });
        Attempt("Раннее завершение экскурсии", [&] { return guided.Finish(); });
        std::cout << "Прогресс после отказов: " << guided.GetProgress() << '\n';
        std::cout << "Текущий зал экскурсии: " << *guided.GetCurrentHall() << '\n';
        guided.ViewExhibit(painting->GetId());
        guided.ViewExhibit(audio->GetId());
        guided.Finish();
        auto& cancelled = museum.StartGuidedVisit(visitor, route);
        cancelled.Cancel();
        Attempt("Просмотр после прерывания", [&] { return cancelled.ViewExhibit(painting->GetId()); });
        museum.ArchiveRoute(route);
        std::cout << "История посещений: " << museum.GetVisitor(visitor).GetVisitHistory().size() << '\n';
        museum.MoveExhibit(audio->GetId(), second);
        museum.ShowHall(hall);
        museum.ShowHall(second);
        Attempt("Архивирование картины", [&] { return museum.ArchiveExhibit(painting->GetId()); });
        Attempt("Просмотр архивной", [&] { return painting->View(); });
        Attempt("Размещение архивной", [&] { return museum.PlaceExhibit(painting->GetId(), hall); });
        const auto finalCounts = museum.GetStatusCounts();
        std::cout << "Статусы после архива (создан/выставлен/архив): "
                  << finalCounts[0] << '/' << finalCounts[1] << '/' << finalCounts[2] << '\n';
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
    std::cout << "Полиморфный vector\n";
    {
        std::vector<std::unique_ptr<BaseExhibit>> exhibits;
        exhibits.push_back(painting->Clone());
        exhibits.push_back(audio->Clone());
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
