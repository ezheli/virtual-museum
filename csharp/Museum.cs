namespace VirtualMuseum;

public sealed class Museum
{
    private static int lastId;
    private readonly List<Hall> halls = [];
    private readonly List<BaseExhibit> exhibits = [];
    private readonly List<TourRoute> routes = [];
    private readonly List<Visitor> visitors = [];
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
        if (exhibit is null) throw new MuseumException("Экспонат не задан.");
        exhibits.EnsureCapacity(exhibits.Count + 1);
        exhibit.Register(Id);
        exhibits.Add(exhibit);
        return true;
    }

    public BaseExhibit? FindExhibit(int id)
    {
        foreach (var exhibit in exhibits)
            if (exhibit.Id == id) return exhibit;
        return null;
    }

    public BaseExhibit? FindExhibit(string title)
    {
        foreach (var exhibit in exhibits)
            if (exhibit.Title == title) return exhibit;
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
            exhibit.Status != ExhibitStatus.Created)
            throw new MuseumException("Размещение невозможно: проверьте музей, зал, состояние и текущее размещение.");
        hall.AddExhibit(exhibit);
        return true;
    }

    public bool MoveExhibit(int exhibitId, int hallId)
    {
        var exhibit = FindExhibit(exhibitId);
        var current = FindPlacement(exhibitId);
        var target = FindHall(hallId);
        if (exhibit is null || current is null || target is null || current == target)
            throw new MuseumException("Перемещение невозможно: проверьте текущий и целевой зал.");
        target.AddExhibit(exhibit);
        current.RemoveExhibit(exhibitId);
        return true;
    }

    public bool DisplayExhibit(int exhibitId)
    {
        var exhibit = FindExhibit(exhibitId);
        if (exhibit is null || FindPlacement(exhibitId) is null)
            throw new MuseumException("Выставление требует размещения в музее.");
        return exhibit.Display(Id);
    }

    public bool ArchiveExhibit(int exhibitId)
    {
        var exhibit = FindExhibit(exhibitId);
        var hall = FindPlacement(exhibitId);
        if (exhibit is null || hall is null)
            throw new MuseumException("Архивирование требует размещённого экспоната.");
        foreach (var route in routes)
            if (route.Status == RouteStatus.Published && route.ContainsExhibit(exhibitId))
                throw new MuseumException("Экспонат входит в опубликованный маршрут.");
        exhibit.Archive(Id);
        hall.RemoveExhibit(exhibitId);
        return true;
    }

    public void ShowHall(int hallId)
    {
        var hall = GetHall(hallId);
        Console.WriteLine($"Зал: {hall.Name}");
        foreach (var exhibit in hall.GetDisplayedExhibits()) Console.WriteLine(exhibit);
    }

    public Hall GetHall(int hallId) => FindHall(hallId) ?? throw new MuseumException("Зал не принадлежит музею.");

    public int? GetExhibitHall(int exhibitId)
    {
        if (FindExhibit(exhibitId) is null) throw new MuseumException("Экспонат не принадлежит музею.");
        return FindPlacement(exhibitId)?.Id;
    }

    public TourRoute GetRoute(int routeId) =>
        routes.Find(route => route.Id == routeId) ?? throw new MuseumException("Маршрут не принадлежит музею.");

    public Visitor GetVisitor(int visitorId) =>
        visitors.Find(visitor => visitor.Id == visitorId) ?? throw new MuseumException("Посетитель не принадлежит музею.");

    public int CreateRoute(string name, string description)
    {
        var route = new TourRoute(name, description);
        routes.Add(route);
        return route.Id;
    }

    public bool AddRouteExhibit(int routeId, int exhibitId)
    {
        GetRoute(routeId).AddExhibit(FindExhibit(exhibitId));
        return true;
    }

    public bool PublishRoute(int routeId) { GetRoute(routeId).Publish(); return true; }

    public bool ArchiveRoute(int routeId)
    {
        var route = GetRoute(routeId);
        foreach (var visitor in visitors)
            if (visitor.GetActiveVisit() is GuidedVisit visit && visit.RouteId == routeId)
                throw new MuseumException("На маршруте активная экскурсия.");
        route.Archive();
        return true;
    }

    public int RegisterVisitor(string name)
    {
        var visitor = new Visitor(name);
        visitors.Add(visitor);
        return visitor.Id;
    }

    public FreeVisit StartFreeVisit(int visitorId) => GetVisitor(visitorId).StartFreeVisit(this);

    public GuidedVisit StartGuidedVisit(int visitorId, int routeId)
    {
        if (GetRoute(routeId).Status != RouteStatus.Published)
            throw new MuseumException("Маршрут не опубликован.");
        return GetVisitor(visitorId).StartGuidedVisit(this, routeId);
    }
}
