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
        if (Diagnostics.TraceLifetime) Console.WriteLine($"Hall: {Name}");
    }

    internal void AddExhibit(BaseExhibit exhibit) => exhibits.Add(exhibit);

    internal void RemoveExhibit(int id) => exhibits.RemoveAll(exhibit => exhibit.Id == id);

    public bool ContainsExhibit(int id) => exhibits.Any(exhibit => exhibit.Id == id);

    public IReadOnlyList<BaseExhibit> GetExhibits() => exhibits.AsReadOnly();

    public IReadOnlyList<BaseExhibit> GetDisplayedExhibits() =>
        exhibits.Where(exhibit => exhibit.IsAvailable).ToList().AsReadOnly();
}
