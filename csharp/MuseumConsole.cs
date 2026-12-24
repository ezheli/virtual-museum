using System.Globalization;
using static System.Console;

namespace VirtualMuseum;

internal static class Diagnostics
{
    internal static bool TraceLifetime { get; set; }
}

internal sealed class MuseumConsole
{
    private readonly Museum museum = new("Виртуальный музей", "Вход свободный");
    private const string HomeMenu = "Виртуальный музей   /   Вход свободный\n1 Администратор   2 Новый посетитель   3 Войти по ID   0 Выход";
    private const string AdminMenu = """
Администратор
1 Обзор   2 Новый зал   3 Изображение   4 Аудио   5 Разместить   6 Перенести
7 Выставить   8 В архив   9 Поиск по названию   10 Копия   11 Подпись
12 Новый маршрут   13 Добавить   14 Убрать   15 Порядок   16 Публикация
17 Архив маршрута   18 Посетители   0 Назад
""";
    private const string GuestMenu = """
1 Залы и экскурсии   2 Самостоятельно   3 По маршруту   4 Войти в зал
5 Просмотреть   6 Рекомендация   7 По времени   8 По алфавиту
9 Завершить   10 Прервать   11 История   12 Предпросмотр   13 Масштаб / фрагмент
0 Сменить роль (посещение сохранится)
""";

    private static string ReadText(string label)
    {
        Write($"{label} > ");
        string s = ReadLine()?.Trim() ?? throw new EndOfStreamException();
        return s.Length > 0 ? s : throw new MuseumException("Введите значение.");
    }

    private static int Number(string label, int minimum = 1)
    {
        if (!int.TryParse(ReadText(label), NumberStyles.None, CultureInfo.InvariantCulture, out int n)
            || n < minimum) throw new MuseumException($"Нужно целое число от {minimum}.");
        return n;
    }

    public void Run(bool empty)
    {
        if (!empty) Seed();
        Visitor? visitor = null;
        bool admin = false;
        while (true)
        {
            try
            {
                if (visitor != null) ShowVisitor(visitor);
                WriteLine("\n" + (visitor != null ? GuestMenu : admin ? AdminMenu : HomeMenu));
                int cmd = Number("Выбор", 0);
                if (cmd == 0)
                {
                    if (!admin && visitor == null) return;
                    admin = false;
                    visitor = null;
                }
                else if (admin) Admin(cmd);
                else if (visitor != null) Guest(visitor, cmd);
                else if (cmd == 1) admin = true;
                else if (cmd == 2) visitor = museum.GetVisitor(museum.RegisterVisitor(ReadText("Имя")));
                else if (cmd == 3) visitor = museum.GetVisitor(Number("ID посетителя"));
                else throw new MuseumException("Нет такого пункта.");
            }
            catch (MuseumException error) { WriteLine($"Ошибка: {error.Message}"); }
            catch (EndOfStreamException) { return; }
        }
    }

    private void Seed()
    {
        int hall = museum.AddHall("Север", "Живопись и звук");
        int coast = museum.AddHall("Побережье", "Морские виды");
        int route = museum.CreateRoute("От леса к морю", "Три остановки в двух залах");
        void Add(int room, BaseExhibit e)
        {
            museum.RegisterExhibit(e);
            museum.PlaceExhibit(e.Id, room);
            museum.DisplayExhibit(e.Id);
            museum.AddRouteExhibit(route, e.Id);
        }
        Add(hall, new ImageExhibit("Сосны", "Этюд", "И. Волкова", "2024", new(40),
            new("pine.jpg", "Свет на стволах"), 1200, 900, 300));
        Add(hall, new AudioExhibit("Ветер", "Аудиогид", "Музей", "2025", new(90),
            new("wind.mp3", "Рассказ художницы"), 70, "Анна"));
        Add(coast, new ImageExhibit("Маяк", "Акварель", "И. Волкова", "2025", new(60),
            new("light.jpg", "Маяк в тумане"), 900, 1200, 200));
        museum.PublishRoute(route);
    }

    private void Card(BaseExhibit e)
    {
        string state = e.Status switch
        {
            ExhibitStatus.Created => "создан", ExhibitStatus.Displayed => "выставлен", _ => "архив"
        };
        string hall = museum.GetExhibitHall(e.Id)?.ToString() ?? "—";
        WriteLine($"[{state} | зал {hall}] {e}");
    }

    private void Overview(bool admin)
    {
        WriteLine("Залы");
        foreach (var h in museum.Halls)
        {
            WriteLine($"#{h.Id} {h.Name} — {h.Description}");
            if (!admin) foreach (var e in h.GetDisplayedExhibits()) Card(e);
        }
        if (admin)
        {
            WriteLine("Каталог");
            foreach (var e in museum.GetCatalog()) Card(e);
        }
        WriteLine("Маршруты");
        foreach (var r in museum.Routes)
        {
            if (!admin && r.Status != RouteStatus.Published) continue;
            string state = r.Status switch
            {
                RouteStatus.Draft => "черновик", RouteStatus.Published => "опубликован", _ => "архив"
            };
            WriteLine($"#{r.Id} {r.Name} — {r.Description} [{state}, {r.GetEstimatedDuration()} с]");
            for (int i = 0; i < r.ExhibitCount; ++i)
            {
                var e = r.GetExhibitAt(i);
                WriteLine($"  {i + 1}. #{e.Id} {e.Title}");
            }
        }
    }

    private static BaseExhibit Create(bool image)
    {
        string title = ReadText("Название");
        string description = ReadText("Описание");
        string author = ReadText("Автор");
        string period = ReadText("Период");
        var duration = new ViewingDuration(Number("Осмотр, с", 0));
        var material = new ExhibitMaterial(ReadText("Источник"), ReadText("Подпись"));
        return image
            ? new ImageExhibit(title, description, author, period, duration, material,
                Number("Ширина"), Number("Высота"), Number("Максимальный масштаб, %"))
            : new AudioExhibit(title, description, author, period, duration, material,
                Number("Длина записи, с"), ReadText("Диктор"));
    }

    private void Admin(int cmd)
    {
        static int Item() => Number("ID экспоната");
        static int Route() => Number("ID маршрута");
        switch (cmd)
        {
            case 1: Overview(true); return;
            case 2: case 12:
                var name = ReadText("Название");
                var info = ReadText("Описание");
                int id = cmd == 2 ? museum.AddHall(name, info) : museum.CreateRoute(name, info);
                WriteLine($"Создан #{id}");
                return;
            case 3: case 4:
                var created = Create(cmd == 3);
                museum.RegisterExhibit(created);
                Card(created);
                return;
            case 5: museum.PlaceExhibit(Item(), Number("ID зала")); break;
            case 6: museum.MoveExhibit(Item(), Number("ID зала")); break;
            case 7: museum.DisplayExhibit(Item()); break;
            case 8: museum.ArchiveExhibit(Item()); break;
            case 9: case 10: case 11:
                var e = (cmd == 9 ? museum.FindExhibit(ReadText("Точное название")) : museum.FindExhibit(Item()))
                    ?? throw new MuseumException("Экспонат не найден.");
                if (cmd == 10)
                {
                    e = e.Clone();
                    museum.RegisterExhibit(e);
                }
                if (cmd == 11) e.UpdateCaption(ReadText("Новая подпись"));
                Card(e);
                return;
            case 13: museum.AddRouteExhibit(Route(), Item()); break;
            case 14: museum.GetRoute(Route()).RemoveExhibit(Item()); break;
            case 15: museum.GetRoute(Route()).MoveExhibit(Item(), Number("Позиция от 1") - 1); break;
            case 16: museum.PublishRoute(Route()); break;
            case 17: museum.ArchiveRoute(Route()); break;
            case 18:
                foreach (var v in museum.Visitors)
                    WriteLine($"#{v.Id} {v.Name}" + (v.HasActiveVisit ? " • в музее" : ""));
                return;
            default: throw new MuseumException("Нет такого пункта.");
        }
        WriteLine("Готово.");
    }

    private void History(Visitor v)
    {
        foreach (var visit in v.GetVisitHistory())
        {
            var name = visit is GuidedVisit tour ? museum.GetRoute(tour.RouteId).Name : "Самостоятельно";
            string state = visit.Status switch
            {
                VisitStatus.Active => "активно", VisitStatus.Cancelled => "прервано",
                VisitStatus.Completed => "завершено", _ => "создано"
            };
            WriteLine($"Посещение #{visit.Id} • {name} • {state} • {(long)visit.GetDuration().TotalSeconds} с");
            foreach (var id in visit.GetViewedExhibits()) WriteLine($"  #{id} {museum.FindExhibit(id)!.Title}");
        }
    }

    private void ShowVisitor(Visitor v)
    {
        Write($"\n#{v.Id} {v.Name}   /   ");
        switch (v.GetActiveVisit())
        {
            case GuidedVisit tour:
                var r = museum.GetRoute(tour.RouteId);
                WriteLine($"{r.Name} • {tour.Progress}/{r.ExhibitCount}");
                if (tour.GetCurrentExhibit() is { } e) Card(e);
                else WriteLine("Маршрут пройден. Выберите 9.");
                break;
            case FreeVisit free:
                if (free.CurrentHall is int h)
                {
                    WriteLine(museum.GetHall(h).Name);
                    foreach (var item in free.GetAvailableExhibits()) Card(item);
                }
                else WriteLine("Выберите зал (4).");
                break;
            default: WriteLine("Начните посещение (2 или 3)."); break;
        }
    }

    private void Guest(Visitor v, int cmd)
    {
        if (cmd == 1) { Overview(false); return; }
        if (cmd == 2) { museum.StartFreeVisit(v.Id); return; }
        if (cmd == 3) { museum.StartGuidedVisit(v.Id, Number("ID маршрута")); return; }
        if (cmd == 11) { History(v); return; }
        var visit = v.GetActiveVisit() ?? throw new MuseumException("Нет активного посещения.");
        if (cmd == 5) { visit.ViewExhibit(Number("ID экспоната")); return; }
        if (cmd == 9) { visit.Finish(); WriteLine("Посещение завершено."); return; }
        if (cmd == 10) { visit.Cancel(); WriteLine("Посещение прервано."); return; }
        if (visit is not FreeVisit free)
            throw new MuseumException("Доступно только при самостоятельном посещении.");
        switch (cmd)
        {
            case 4: free.EnterHall(Number("ID зала")); return;
            case 6: break;
            case 7: free.SetRecommendationPolicy(new ShortestFirst()); break;
            case 8: free.SetRecommendationPolicy(new AlphabeticalOrder()); break;
            case 12: case 13:
                var e = free.GetAvailableExhibit(Number("ID экспоната"));
                if (cmd == 12) ((IPreviewable)e).Preview();
                else if (e is ImageExhibit image) image.Zoom(Number("Масштаб, %"));
                else if (e is AudioExhibit audio) audio.PlayFragment(Number("Начало, с", 0), Number("Конец, с"));
                return;
            default: throw new MuseumException("Нет такого пункта.");
        }
        WriteLine(free.GetRecommendedExhibit() is { } result
            ? $"Рекомендуем #{result.Id} {result.Title}" : "Нет новых экспонатов в текущем зале.");
    }
}
