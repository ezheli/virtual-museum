using System.Runtime.CompilerServices;
using System.Text;

namespace VirtualMuseum;

internal static class Program
{
    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        Console.WriteLine("=== 1. Композиция, агрегация, правила музея ===");
        var painting = new Exhibit("Морской пейзаж", "Картина с видом на море.");
        var sketch = new Exhibit("Эскиз корабля", "Карандашный рисунок.");
        RunMuseumScenario(painting, sketch);
        Console.WriteLine("После выхода из метода внешние экспонаты доступны:");
        painting.Describe();
        sketch.Describe();

        Console.WriteLine("\n=== 2. Копирование структуры ===");
        var duration = new ViewingDuration(120);
        ViewingDuration copy = duration;
        copy.Extend(30);
        Console.WriteLine($"Исходная структура: {duration} ({duration.Seconds} с)");
        Console.WriteLine($"Изменённая копия: {copy} ({copy.Seconds} с)");

        Console.WriteLine("\n=== 3. Освобождение ресурса ===");
        string journalPath = Path.Combine(AppContext.BaseDirectory, "museum-journal.log");
        using (var journal = new EventJournal(journalPath))
        {
            journal.Write("Демонстрация посещения музея.");
            Console.WriteLine("Выход из блока using.");
        }
        Console.WriteLine("После using.");

        Console.WriteLine("\n=== 4. Сборщик мусора ===");
        WeakReference observation = CreateUnreachableExhibit();
        Console.WriteLine($"После возврата из метода: IsAlive = {observation.IsAlive}");
        Console.WriteLine("Вызов GC.Collect() и ожидание финализаторов.");
        GC.Collect();
        GC.WaitForPendingFinalizers();
        GC.Collect();
        Console.WriteLine($"После сборки: IsAlive = {observation.IsAlive}");

        // Корни основного сценария сохраняются на время демонстрации GC.
        GC.KeepAlive(painting);
        GC.KeepAlive(sketch);
        Console.WriteLine("\nЗавершение Main.");
    }

    private static void RunMuseumScenario(Exhibit painting, Exhibit sketch)
    {
        var museum = new Museum("Виртуальный музей", "Коллекция искусства.",
                                "Морская живопись", "Картины и эскизы.");
        Console.WriteLine(museum);
        museum.ShowHall();
        museum.ShowCatalog();

        museum.PlaceExhibit(painting);
        museum.RegisterExhibit(painting);
        painting.Describe();
        museum.ArchiveExhibit(painting);
        museum.DisplayExhibit(painting);
        museum.PlaceExhibit(painting);
        museum.PlaceExhibit(painting);

        Console.WriteLine("Копирование ссылки на экспонат:");
        Exhibit alias = painting;
        Console.WriteLine($"Один объект: {ReferenceEquals(painting, alias)}");
        Console.WriteLine($"Исходная ссылка до изменения: {painting}");
        museum.DisplayExhibit(alias);
        Console.WriteLine($"Исходная ссылка после изменения через alias: {painting}");
        painting.View();
        museum.ShowHall();
        museum.ArchiveExhibit(painting);
        painting.View();
        museum.PlaceExhibit(painting);

        museum.RegisterExhibit(sketch);
        museum.PlaceExhibit(sketch);
        museum.ShowHall();
        museum.ShowCatalog();
        Console.WriteLine("Выход из метода со ссылкой на музей.");
    }

    [MethodImpl(MethodImplOptions.NoInlining)]
    private static WeakReference CreateUnreachableExhibit()
    {
        var exhibit = new Exhibit("Миниатюра", "Маленький портрет.");
        exhibit.Describe();
        return new WeakReference(exhibit);
    }
}
