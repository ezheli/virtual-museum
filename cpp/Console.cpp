#include "Diagnostics.hpp"
#include "Museum.hpp"
#include "ImageExhibit.hpp"
#include "AudioExhibit.hpp"
#include "MuseumException.hpp"
#include <charconv>
#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace {
using std::cout;
using std::string;
struct EndInput {};

constexpr auto guestMenu = R"(1 Залы и экскурсии   2 Самостоятельно   3 По маршруту   4 Войти в зал
5 Просмотреть   6 Рекомендация   7 По времени   8 По алфавиту
9 Завершить   10 Прервать   11 История   12 Предпросмотр   13 Масштаб / фрагмент
0 Сменить роль (посещение сохранится))";

constexpr auto adminMenu = R"(Администратор
1 Обзор   2 Новый зал   3 Изображение   4 Аудио   5 Разместить   6 Перенести
7 Выставить   8 В архив   9 Поиск по названию   10 Копия   11 Подпись
12 Новый маршрут   13 Добавить   14 Убрать   15 Порядок   16 Публикация
17 Архив маршрута   18 Посетители   0 Назад)";

constexpr auto homeMenu = R"(Виртуальный музей   /   Вход свободный
1 Администратор   2 Новый посетитель   3 Войти по ID   0 Выход)";

string Trim(const string& s) {
    auto first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) throw MuseumException("Введите значение.");
    return s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
}

string Read(const string& label) {
    cout << label << " > " << std::flush;
#ifdef _WIN32
    // Use Unicode for keyboard input even on consoles with a legacy input code page.
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(input, &mode)) {
        std::wstring line;
        wchar_t buffer[256];
        DWORD count;
        do {
            if (!ReadConsoleW(input, buffer, 256, &count, nullptr) || !count) throw EndInput{};
            line.append(buffer, count);
        } while (line.back() != L'\n');
        if (line.front() == 26) throw EndInput{};
        const int length = WideCharToMultiByte(CP_UTF8, 0, line.c_str(), -1, nullptr, 0, nullptr, nullptr);
        string utf8(length, '\0');
        if (!WideCharToMultiByte(CP_UTF8, 0, line.c_str(), -1, utf8.data(), length, nullptr, nullptr))
            throw MuseumException("Не удалось прочитать строку.");
        utf8.pop_back();
        return Trim(utf8);
    }
#endif
    string s;
    if (!std::getline(std::cin, s)) throw EndInput{};
    return Trim(s);
}

int Number(const string& label, int minimum = 1) {
    auto s = Read(label);
    int n = 0;
    auto end = s.data() + s.size();
    auto result = std::from_chars(s.data(), end, n);
    if (result.ec != std::errc{} || result.ptr != end || n < minimum)
        throw MuseumException("Нужно целое число от " + std::to_string(minimum) + ".");
    return n;
}

void Seed(Museum& m) {
    int hall = m.AddHall("Север", "Живопись и звук");
    int coast = m.AddHall("Побережье", "Морские виды");
    int route = m.CreateRoute("От леса к морю", "Три остановки в двух залах");
    auto add = [&](int room, std::shared_ptr<BaseExhibit> e) {
        m.RegisterExhibit(e);
        m.PlaceExhibit(e->GetId(), room);
        m.DisplayExhibit(e->GetId());
        m.AddRouteExhibit(route, e->GetId());
    };
    add(hall, std::make_shared<ImageExhibit>("Сосны", "Этюд", "И. Волкова", "2024", 40,
        std::make_shared<ExhibitMaterial>("pine.jpg", "Свет на стволах"), 1200, 900, 300));
    add(hall, std::make_shared<AudioExhibit>("Ветер", "Аудиогид", "Музей", "2025", 90,
        std::make_shared<ExhibitMaterial>("wind.mp3", "Рассказ художницы"), 70, "Анна"));
    add(coast, std::make_shared<ImageExhibit>("Маяк", "Акварель", "И. Волкова", "2025", 60,
        std::make_shared<ExhibitMaterial>("light.jpg", "Маяк в тумане"), 900, 1200, 200));
    m.PublishRoute(route);
}

void Card(const Museum& m, const BaseExhibit& e) {
    static constexpr const char* states[]{"создан", "выставлен", "архив"};
    auto hall = m.GetExhibitHall(e.GetId());
    cout << "[" << states[static_cast<int>(e.GetStatus())] << " | зал "
         << (hall ? std::to_string(*hall) : "—") << "] " << e << '\n';
}

void Overview(const Museum& m, bool admin) {
    cout << "Залы\n";
    for (auto h : m.GetHalls()) {
        cout << "#" << h->GetId() << " " << h->GetName() << " — " << h->GetDescription() << '\n';
        if (!admin) for (auto& e : h->GetDisplayedExhibits()) Card(m, *e);
    }
    if (admin) {
        cout << "Каталог\n";
        for (auto& e : m.GetCatalog()) Card(m, *e);
    }
    cout << "Маршруты\n";
    for (auto r : m.GetRoutes()) {
        if (!admin && r->GetStatus() != RouteStatus::Published) continue;
        static constexpr const char* states[]{"черновик", "опубликован", "архив"};
        cout << "#" << r->GetId() << " " << r->GetName() << " — " << r->GetDescription()
             << " [" << states[static_cast<int>(r->GetStatus())] << ", "
             << r->GetEstimatedDuration() << " с]\n";
        for (size_t i = 0; i < r->GetExhibitCount(); ++i) {
            auto e = r->GetExhibitAt(i);
            cout << "  " << i + 1 << ". #" << e->GetId() << " " << e->GetTitle() << '\n';
        }
    }
}

std::shared_ptr<BaseExhibit> Create(bool image) {
    auto title = Read("Название");
    auto description = Read("Описание");
    auto author = Read("Автор");
    auto period = Read("Период");
    int duration = Number("Осмотр, с", 0);
    auto source = Read("Источник");
    auto material = std::make_shared<ExhibitMaterial>(source, Read("Подпись"));
    if (image) {
        int width = Number("Ширина");
        int height = Number("Высота");
        return std::make_shared<ImageExhibit>(title, description, author, period, duration,
            material, width, height, Number("Максимальный масштаб, %"));
    }
    int length = Number("Длина записи, с");
    return std::make_shared<AudioExhibit>(title, description, author, period, duration,
        material, length, Read("Диктор"));
}

void Admin(Museum& m, int cmd) {
    auto item = [] { return Number("ID экспоната"); };
    auto route = [] { return Number("ID маршрута"); };
    switch (cmd) {
    case 1: return Overview(m, true);
    case 2: case 12: {
        auto name = Read("Название");
        auto info = Read("Описание");
        int id = cmd == 2 ? m.AddHall(name, info) : m.CreateRoute(name, info);
        cout << "Создан #" << id << '\n';
        return;
    }
    case 3: case 4: {
        auto e = Create(cmd == 3);
        m.RegisterExhibit(e);
        return Card(m, *e);
    }
    case 5: case 6: {
        int id = item();
        int hall = Number("ID зала");
        if (cmd == 5) m.PlaceExhibit(id, hall);
        else m.MoveExhibit(id, hall);
        break;
    }
    case 7: m.DisplayExhibit(item()); break;
    case 8: m.ArchiveExhibit(item()); break;
    case 9: case 10: case 11: {
        auto e = cmd == 9 ? m.FindExhibit(Read("Точное название")) : m.FindExhibit(item());
        if (!e) throw MuseumException("Экспонат не найден.");
        if (cmd == 10) {
            e = e->Clone();
            m.RegisterExhibit(e);
        }
        if (cmd == 11) e->UpdateCaption(Read("Новая подпись"));
        return Card(m, *e);
    }
    case 13: case 14: case 15: {
        int r = route();
        if (cmd != 13) m.GetRoute(r);
        int id = item();
        if (cmd == 13) m.AddRouteExhibit(r, id);
        if (cmd == 14) m.GetRoute(r).RemoveExhibit(id);
        if (cmd == 15) m.GetRoute(r).MoveExhibit(id, Number("Позиция от 1") - 1);
        break;
    }
    case 16: m.PublishRoute(route()); break;
    case 17: m.ArchiveRoute(route()); break;
    case 18:
        for (auto v : m.GetVisitors()) cout << "#" << v->GetId() << " " << v->GetName()
            << (v->HasActiveVisit() ? " • в музее" : "") << '\n';
        return;
    default: throw MuseumException("Нет такого пункта.");
    }
    cout << "Готово.\n";
}

void History(const Museum& m, const Visitor& v) {
    static constexpr const char* states[]{"создано", "активно", "завершено", "прервано"};
    for (auto visit : v.GetVisitHistory()) {
        auto tour = dynamic_cast<const GuidedVisit*>(visit);
        cout << "Посещение #" << visit->GetId() << " • "
             << (tour ? m.GetRoute(tour->GetRouteId()).GetName() : "Самостоятельно")
             << " • " << states[static_cast<int>(visit->GetStatus())] << " • "
             << visit->GetDuration() << " с\n";
        for (int id : visit->GetViewedExhibits())
            cout << "  #" << id << " " << m.FindExhibit(id)->GetTitle() << '\n';
    }
}

void ShowVisitor(const Museum& m, Visitor& v) {
    cout << "\n#" << v.GetId() << " " << v.GetName() << "   /   ";
    auto active = v.GetActiveVisit();
    if (auto tour = dynamic_cast<GuidedVisit*>(active)) {
        auto& r = m.GetRoute(tour->GetRouteId());
        cout << r.GetName() << " • " << tour->GetProgress() << "/" << r.GetExhibitCount() << '\n';
        if (auto e = tour->GetCurrentExhibit()) Card(m, *e);
        else cout << "Маршрут пройден. Выберите 9.\n";
    } else if (auto free = dynamic_cast<FreeVisit*>(active)) {
        if (auto h = free->GetCurrentHall()) {
            cout << m.GetHall(*h).GetName() << '\n';
            for (auto& e : free->GetAvailableExhibits()) Card(m, *e);
        } else cout << "Выберите зал (4).\n";
    } else cout << "Начните посещение (2 или 3).\n";
}

void Guest(Museum& m, Visitor& v, int cmd) {
    if (cmd == 1) return Overview(m, false);
    if (cmd == 2) { m.StartFreeVisit(v.GetId()); return; }
    if (cmd == 3) { m.StartGuidedVisit(v.GetId(), Number("ID маршрута")); return; }
    if (cmd == 11) return History(m, v);
    auto visit = v.GetActiveVisit();
    if (!visit) throw MuseumException("Нет активного посещения.");
    if (cmd == 5) { visit->ViewExhibit(Number("ID экспоната")); return; }
    if (cmd == 9) { visit->Finish(); cout << "Посещение завершено.\n"; return; }
    if (cmd == 10) { visit->Cancel(); cout << "Посещение прервано.\n"; return; }
    auto free = dynamic_cast<FreeVisit*>(visit);
    if (!free) throw MuseumException("Доступно только при самостоятельном посещении.");
    switch (cmd) {
    case 4: free->EnterHall(Number("ID зала")); return;
    case 7: free->SetRecommendationPolicy(std::make_unique<ShortestFirst>()); break;
    case 8: free->SetRecommendationPolicy(std::make_unique<AlphabeticalOrder>()); break;
    case 6: break;
    case 12: case 13: {
        auto e = free->GetAvailableExhibit(Number("ID экспоната"));
        if (cmd == 12) dynamic_cast<IPreviewable&>(*e).Preview();
        else if (auto image = dynamic_cast<ImageExhibit*>(e.get())) image->Zoom(Number("Масштаб, %"));
        else {
            int start = Number("Начало, с", 0);
            dynamic_cast<AudioExhibit&>(*e).PlayFragment(start, Number("Конец, с"));
        }
        return;
    }
    default: throw MuseumException("Нет такого пункта.");
    }
    if (auto e = free->GetRecommendedExhibit()) cout << "Рекомендуем #" << e->GetId() << " " << e->GetTitle() << '\n';
    else cout << "Нет новых экспонатов в текущем зале.\n";
}
}

int RunConsole(bool empty) {
    Museum museum("Виртуальный музей", "Вход свободный");
    if (!empty) Seed(museum);
    bool admin = false;
    Visitor* visitor = nullptr;
    while (true) {
        try {
            if (visitor) ShowVisitor(museum, *visitor);
            cout << '\n' << (visitor ? guestMenu : admin ? adminMenu : homeMenu) << '\n';
            int cmd = Number("Выбор", 0);
            if (!cmd) {
                if (!admin && !visitor) return 0;
                admin = false;
                visitor = nullptr;
            } else if (admin) Admin(museum, cmd);
            else if (visitor) Guest(museum, *visitor, cmd);
            else if (cmd == 1) admin = true;
            else if (cmd == 2) visitor = &museum.GetVisitor(museum.RegisterVisitor(Read("Имя")));
            else if (cmd == 3) visitor = &museum.GetVisitor(Number("ID посетителя"));
            else throw MuseumException("Нет такого пункта.");
        } catch (const MuseumException& e) {
            cout << "Ошибка: " << e.what() << '\n';
        } catch (const EndInput&) { return 0; }
    }
}
