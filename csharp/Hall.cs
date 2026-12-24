namespace VirtualMuseum;

public sealed class Hall
{
    private static int lastId;
    private readonly List<BaseExhibit> exhibits = [];
    public int Id { get; } = ++lastId;
    public string Name { get; }
    public string Description { get; }

    internal Hall(string name, string description)
    {
        Name = name;
        Description = description;
        Console.WriteLine($"Hall: {Name}");
    }

    internal void AddExhibit(BaseExhibit exhibit) => exhibits.Add(exhibit);

    internal void RemoveExhibit(int id)
    {
        for (int i = 0; i < exhibits.Count; ++i)
        {
            if (exhibits[i].Id != id) continue;
            exhibits.RemoveAt(i);
            return;
        }
    }

    public bool ContainsExhibit(int id)
    {
        foreach (var exhibit in exhibits)
            if (exhibit.Id == id) return true;
        return false;
    }

    public IReadOnlyList<BaseExhibit> GetExhibits() => exhibits.AsReadOnly();

    public IReadOnlyList<BaseExhibit> GetDisplayedExhibits()
    {
        List<BaseExhibit> result = [];
        foreach (var exhibit in exhibits)
            if (exhibit.IsAvailable) result.Add(exhibit);
        return result.AsReadOnly();
    }
}

