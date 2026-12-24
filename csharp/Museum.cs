namespace VirtualMuseum;

public class Museum
{
    private static int nextId;
    private readonly Hall hall;
    private readonly List<Exhibit> exhibits = [];

    public int Id { get; }
    public string Name { get; }
    public string Description { get; }

    public Museum(string name, string description, string hallName, string hallDescription)
    {
        Id = Interlocked.Increment(ref nextId);
        Name = name;
        Description = description;
        hall = new Hall(hallName, hallDescription);
        Console.WriteLine($"Создан музей #{Id} «{Name}»");
    }

    public void ShowHall() => hall.ShowExhibits();

    public bool RegisterExhibit(Exhibit exhibit)
    {
        if (!exhibit.RegisterTo(this))
            return false;

        exhibits.Add(exhibit);
        Console.WriteLine($"Зарегистрирован экспонат «{exhibit.Title}»");
        return true;
    }

    private bool CheckMembership(Exhibit exhibit)
    {
        if (!ReferenceEquals(exhibit.RegisteredMuseum, this))
        {
            Console.WriteLine("Отказ: экспонат не зарегистрирован в этом музее.");
            return false;
        }

        return true;
    }

    public bool PlaceExhibit(Exhibit exhibit) => CheckMembership(exhibit) && hall.AddExhibit(exhibit);

    public bool DisplayExhibit(Exhibit exhibit) => CheckMembership(exhibit) && exhibit.Display();

    public bool ArchiveExhibit(Exhibit exhibit) => CheckMembership(exhibit) && exhibit.Archive();

    public void ShowCatalog()
    {
        Console.WriteLine($"Каталог музея «{Name}»: {Description}");
        if (exhibits.Count == 0)
            Console.WriteLine("  Каталог пуст.");

        foreach (Exhibit exhibit in exhibits)
            exhibit.Describe();
    }

    public override string ToString() => $"Музей #{Id} «{Name}» | {hall} | каталог: {exhibits.Count}";
}
