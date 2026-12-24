namespace VirtualMuseum;

public class Hall
{
    private static int nextId;
    private readonly List<Exhibit> exhibits = [];

    public int Id { get; }
    public string Name { get; }
    public string Description { get; }

    internal Hall(string name, string description)
    {
        Id = Interlocked.Increment(ref nextId);
        Name = name;
        Description = description;
        Console.WriteLine($"Создан зал #{Id} «{Name}»");
    }

    public bool ContainsExhibit(Exhibit exhibit) => exhibits.Contains(exhibit);

    internal bool AddExhibit(Exhibit exhibit)
    {
        if (!exhibit.PlaceIn(this))
            return false;

        exhibits.Add(exhibit);
        Console.WriteLine($"Размещён экспонат «{exhibit.Title}» в зале «{Name}»");
        return true;
    }

    internal bool RemoveExhibit(Exhibit exhibit)
    {
        if (!ContainsExhibit(exhibit) || exhibit.IsAvailable)
        {
            Console.WriteLine("Отказ: экспонат отсутствует в зале или ещё выставлен.");
            return false;
        }

        exhibits.Remove(exhibit);
        exhibit.DetachFrom(this);
        return true;
    }

    public void ShowExhibits()
    {
        Console.WriteLine($"Зал «{Name}»: {Description}");
        if (exhibits.Count == 0)
            Console.WriteLine("  Зал пуст.");

        foreach (Exhibit exhibit in exhibits)
            exhibit.Describe();
    }

    public override string ToString() => $"Зал #{Id} «{Name}» | экспонатов: {exhibits.Count}";
}
