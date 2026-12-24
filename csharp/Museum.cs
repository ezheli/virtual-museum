namespace VirtualMuseum;

public sealed class Museum
{
    private static int lastId;
    private readonly List<Hall> halls = [];
    private readonly List<BaseExhibit> exhibits = [];
    public int Id { get; } = ++lastId;
    public string Name { get; }
    public string Description { get; }

    public Museum(string name, string description)
    {
        Name = name;
        Description = description;
        Console.WriteLine($"Museum: {Name}");
    }

    public void ShowCatalog()
    {
        Console.WriteLine("Каталог музея:");
        foreach (var exhibit in exhibits) Console.WriteLine(exhibit);
    }

    public int AddHall(string name, string description)
    {
        var hall = new Hall(name, description);
        halls.Add(hall);
        return hall.Id;
    }

    public bool RegisterExhibit(BaseExhibit exhibit)
    {
        if (!exhibit.Register(Id)) return false;
        exhibits.Add(exhibit);
        return true;
    }

    public BaseExhibit? FindExhibit(int id)
    {
        foreach (var exhibit in exhibits)
            if (exhibit.Id == id) return exhibit;
        return null;
    }

    private Hall? FindHall(int id)
    {
        foreach (var hall in halls)
            if (hall.Id == id) return hall;
        return null;
    }

    private Hall? FindPlacement(int exhibitId)
    {
        foreach (var hall in halls)
            if (hall.ContainsExhibit(exhibitId)) return hall;
        return null;
    }

    public bool PlaceExhibit(int exhibitId, int hallId)
    {
        var exhibit = FindExhibit(exhibitId);
        var hall = FindHall(hallId);
        if (exhibit is null || hall is null || FindPlacement(exhibitId) is not null ||
            exhibit.Status != ExhibitStatus.Created) return false;
        hall.AddExhibit(exhibit);
        return true;
    }

    public bool MoveExhibit(int exhibitId, int hallId)
    {
        var exhibit = FindExhibit(exhibitId);
        var current = FindPlacement(exhibitId);
        var target = FindHall(hallId);
        if (exhibit is null || current is null || target is null || current == target) return false;
        target.AddExhibit(exhibit);
        current.RemoveExhibit(exhibitId);
        return true;
    }

    public bool DisplayExhibit(int exhibitId) =>
        FindPlacement(exhibitId) is not null && FindExhibit(exhibitId)?.Display(Id) == true;

    public bool ArchiveExhibit(int exhibitId)
    {
        var exhibit = FindExhibit(exhibitId);
        var hall = FindPlacement(exhibitId);
        if (exhibit is null || hall is null || !exhibit.Archive(Id)) return false;
        hall.RemoveExhibit(exhibitId);
        return true;
    }

    public void ShowHall(int hallId)
    {
        if (FindHall(hallId) is not Hall hall) return;
        Console.WriteLine($"Зал: {hall.Name}");
        foreach (var exhibit in hall.GetDisplayedExhibits()) Console.WriteLine(exhibit);
    }
}

